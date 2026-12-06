/*=============================================================================

 File   : transform.cpp
 Desc   : Recipe に基づいてチャンネル変換を実行する

 ------------------------------------------------------------------------------

 Date   : 2026/12/07
 Author : Ushimaru Hayato

===============================================================================*/

#include "texloom/transform.hpp"
#include "texloom/recipe.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <utility>
#include <variant>

namespace
{
/// @brief ピクセルループ内での variant 解決や反転分岐を避けるための事前解決済みチャンネル情報
struct ResolvedChannel
{
    const std::uint8_t* src_pixels = nullptr; // 入力画像のピクセル配列先頭 (定数ソースの場合は nullptr)
    std::size_t src_offset = 0;               // 参照するチャンネルのオフセット (0:R, 1:G, 2:B, 3:A)
    std::uint8_t constant_value = 0;          // 定数ソース時の出力値 (反転適用済み)
    std::uint8_t xor_mask = 0x00;             // 反転用ビットマスク (反転あり: 0xFF, なし: 0x00)

    static ResolvedChannel from_input(const texloom::Image& img, texloom::Channel ch, bool invert)
    {
        return ResolvedChannel{.src_pixels = img.pixels.data(),
                               .src_offset = static_cast<std::uint8_t>(ch),
                               .xor_mask = static_cast<std::uint8_t>(invert ? 0xFFu : 0x00u)};
    }

    static ResolvedChannel from_constant(std::uint8_t value, bool invert)
    {
        return ResolvedChannel{.constant_value = (invert ? static_cast<std::uint8_t>(255u - value) : value)};
    }

    /// @brief 指定ピクセルに対するこのチャンネルの出力値を取得する
    /// @param base ピクセル先頭のバイトオフセット (pixel_index * Image::kNumChannel)
    std::uint8_t sample(std::size_t base) const noexcept
    {
        return src_pixels ? static_cast<std::uint8_t>(src_pixels[base + src_offset] ^ xor_mask) : constant_value;
    }
};

} // namespace

namespace texloom
{

/// @brief 入力画像群と Recipe からチャンネル変換後の新しい Image を生成する
Result<Image> transform(std::span<const Image> inputs, const Recipe& recipe)
{
    if (inputs.empty())
        return std::unexpected(Error{ErrorCode::InvalidInput, "Input images must not be empty"});

    // 出力画像のサイズ
    // (まずはレシピに従って基準サイズを決めていく。もし決まらなかったらinputsの先頭を基準サイズとして採用)
    std::uint32_t out_width = 0, out_height = 0;

    // レシピのチャンネル情報
    std::array<ResolvedChannel, Image::kNumChannel> resolved;

    // 入力画像たちに対してレシピが一致してるか(利用できるか)を確認
    for (std::size_t c = 0; c < Image::kNumChannel; c++)
    {
        const auto& channel = recipe.channels[c];

        // チャンネルのソース元が入力画像の場合
        if (const auto* input_source = std::get_if<InputChannel>(&channel.source))
        {
            if (input_source->input_index >= inputs.size())
                return std::unexpected(
                    Error{ErrorCode::InvalidRecipe,
                          std::format("Recipe references input slot {}, but only {} input(s) provided",
                                      input_source->input_index, inputs.size())});

            auto& img = inputs[input_source->input_index];

            if (img.empty() || img.pixels.size() != img.byte_size())
                return std::unexpected(
                    Error{ErrorCode::InvalidInput,
                          std::format("Input image at slot {} is empty or has a mismatched pixel buffer size",
                                      input_source->input_index)});

            // まだout_widthが0のとき、この１つ目のimgのwidth/heightを基準サイズとして採用
            if (out_width == 0)
            {
                out_width = img.width;
                out_height = img.height;
            }
            // out_widthが決まっていて(基準サイズがすでに決まっていて)、それらと入力画像のサイズが一致しない場合はエラー
            else if ((img.width != out_width) || (img.height != out_height))
                return std::unexpected(
                    Error{ErrorCode::DimensionMismatch,
                          std::format("Input image at slot {} has dimensions {}x{}, expected {}x{}",
                                      input_source->input_index, img.width, img.height, out_width, out_height)});

            resolved[c] = ResolvedChannel::from_input(img, static_cast<Channel>(input_source->channel), channel.invert);
        }
        else if (const auto* const_source = std::get_if<ConstantChannel>(&channel.source))
        {
            resolved[c] = ResolvedChannel::from_constant(const_source->value, channel.invert);
        }
    }

    // レシピを確認しても、出力画像の予定サイズが未定だった場合、inputsの先頭を基準としてサイズを決定
    if (out_width == 0)
    {
        out_width = inputs[0].width;
        out_height = inputs[0].height;
    }

    // 画像サイズに合わせた空のカラーバッファを作成
    auto out_result = Image::create(out_width, out_height);
    if (!out_result)
        return std::unexpected(out_result.error());

    Image output_img = std::move(*out_result);

    // 先頭から探索して、レシピに合わせてピクセルの色を確定させていく

    // ピクセル単位でループ
    const std::size_t total_bytes = output_img.byte_size();
    for (std::size_t base = 0; base < total_bytes; base += Image::kNumChannel)
    {
        // 各チャンネル(R,G,B,A)ごとにRecipeから色を確定
        for (std::size_t c = 0; c < Image::kNumChannel; c++)
        {
            output_img.pixels[base + c] = resolved[c].sample(base);
        }
    }

    return output_img;
}

} // namespace texloom
