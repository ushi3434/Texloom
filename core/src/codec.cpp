/*=============================================================================

 File   : codec.cpp
 Desc   : エンコード・デコード処理を実装

 ------------------------------------------------------------------------------

 Date   : 2026/12/15
 Author : Ushimaru Hayato

===============================================================================*/

#include "texloom/codec.hpp"
#include "texloom/image.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <limits>
#include <memory>
#include <new>
#include <stb_image.h>
#include <stb_image_write.h>
#include <utility>

namespace texloom
{

namespace
{

/// @brief std::visitで複数のラムダをまとめて渡すためのヘルパー
template <class... Ts> struct Overloaded : Ts...
{
    using Ts::operator()...;
};

/// @brief stbi_writeのコールバック関数に渡すコンテキスト
struct WriteContext
{
    /// @brief エンコード結果のバイト列
    std::vector<Byte> buffer;

    /// @brief メモリ不足フラグ
    bool out_of_memory = false;
};

/// @brief stbi_writeのコールバック用関数
/// @detail context内部にあるバッファにエンコード結果を書き込んでいます
void write_callback(void* context, void* data, int size) noexcept
{

    WriteContext* ctx = static_cast<WriteContext*>(context);

    if (!ctx || ctx->out_of_memory || !data || size <= 0)
        return;

    try
    {
        const Byte* byte_data = static_cast<const Byte*>(data);
        ctx->buffer.insert(ctx->buffer.end(), byte_data, byte_data + size);
    }
    catch (const std::bad_alloc&)
    {
        ctx->out_of_memory = true;
        return;
    }
}

} // namespace

Result<Image> decode(std::span<const Byte> data)
{
    // 入力サイズ検証
    if (data.empty() || data.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        return std::unexpected(Error{ErrorCode::InvalidInput, "Input data is empty or too large to decode"});

    // ヘッダのデータをみてサイズ事前検証
    // (画像本体をデコードする前に、サイズが妥当かどうかを確認する)
    int width = 0, height = 0, channels = 0;
    int result = stbi_info_from_memory(data.data(), static_cast<int>(data.size()), &width, &height, &channels);

    if (result == 0)
    {
        const char* reason = stbi_failure_reason();
        reason = reason ? reason : "Failed to read image info from input data";
        return std::unexpected(Error{ErrorCode::DecodeFailed, reason});
    }

    // サイズ検証
    if (width <= 0 || height <= 0 || width > static_cast<int>(Image::kMaxDimension) ||
        height > static_cast<int>(Image::kMaxDimension))
    {
        return std::unexpected(
            Error{ErrorCode::InvalidDimension, std::format("Image dimensions {}x{} exceed maximum allowed size {}",
                                                           width, height, Image::kMaxDimension)});
    }

    using StbiPtr = std::unique_ptr<stbi_uc, decltype(&stbi_image_free)>;

    // デコード
    // stb_imageは8bit RGBAに変換して返す
    StbiPtr decoded(stbi_load_from_memory(data.data(), static_cast<int>(data.size()), &width, &height, &channels,
                                          Image::kNumChannel),
                    &stbi_image_free);

    if (!decoded)
    {
        const char* reason = stbi_failure_reason();
        reason = reason ? reason : "Failed to decode image from input data";
        return std::unexpected(Error{ErrorCode::DecodeFailed, reason});
    }

    // Imageオブジェクトを作成
    auto image_result = Image::create(static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height));
    if (!image_result)
        return std::unexpected(image_result.error());

    Image image = std::move(*image_result);

    // デコードしたデータをImageオブジェクトにコピー
    // stb_imageは8bit RGBAに変換して返すので、Imageのバッファにそのままコピーする
    std::copy_n(decoded.get(), image.byte_size(), image.pixels.data());

    return image;
}

Result<std::vector<Byte>> encode(const Image& image, const EncodeOptions& options)
{
    // 入力画像のチェック
    if (image.empty() || image.pixels.size() != image.byte_size())
        return std::unexpected(Error{ErrorCode::InvalidInput, "Image is empty or has invalid pixel data"});

    // サイズチェック
    if (image.width > Image::kMaxDimension || image.height > Image::kMaxDimension)
        return std::unexpected(Error{ErrorCode::InvalidDimension, "Image dimensions exceed maximum allowed size"});

    // エンコード語のコールバック用コンテキスト
    WriteContext context;

    // フォーマットごとにエンコードを実行します
    const Result<void> encode_result = std::visit(
        Overloaded{[&](const PngOptions&) -> Result<void>
                   {
                       // PNGエンコード
                       const int ok = stbi_write_png_to_func(
                           write_callback, &context, static_cast<int>(image.width), static_cast<int>(image.height),
                           Image::kNumChannel, image.pixels.data(), static_cast<int>(image.width * Image::kNumChannel));
                       if (ok == 0)
                           return std::unexpected(Error{ErrorCode::EncodeFailed, "Failed to encode PNG image"});
                       return {};
                   },
                   [&](const JpgOptions& opts) -> Result<void>
                   {
                       // JPEGエンコード

                       // JPEGの品質は1～100の範囲で指定する必要があります
                       if (opts.quality < 1 || 100 < opts.quality)
                           return std::unexpected(
                               Error{ErrorCode::InvalidInput, "JPEG quality must be between 1 and 100"});

                       const int ok = stbi_write_jpg_to_func(write_callback, &context, static_cast<int>(image.width),
                                                             static_cast<int>(image.height), Image::kNumChannel,
                                                             image.pixels.data(), opts.quality);

                       if (ok == 0)
                           return std::unexpected(Error{ErrorCode::EncodeFailed, "Failed to encode JPEG image"});
                       return {};
                   },
                   [&](const TgaOptions&) -> Result<void>
                   {
                       // TGAエンコード
                       const int ok = stbi_write_tga_to_func(write_callback, &context, static_cast<int>(image.width),
                                                             static_cast<int>(image.height), Image::kNumChannel,
                                                             image.pixels.data());

                       if (ok == 0)
                           return std::unexpected(Error{ErrorCode::EncodeFailed, "Failed to encode TGA image"});
                       return {};
                   }},
        options);

    // メモリ不足が発生した場合はエラーを返す
    if (context.out_of_memory)
        return std::unexpected(Error{ErrorCode::OutOfMemory, "Out of memory while encoding image"});

    // エンコード結果のチェック
    if(!encode_result)
        return std::unexpected(encode_result.error());

    return std::move(context.buffer);
}

} // namespace texloom
