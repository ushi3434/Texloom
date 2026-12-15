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
#include <stb_image.h>
#include <stb_image_write.h>
#include <utility>

namespace texloom
{

Result<Image> decode(std::span<const Byte> data)
{
    // 入力サイズ検証
    if (data.empty() || data.size() > std::numeric_limits<int>::max())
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
    // TODO: 実装
    (void)image;
    (void)options;
    return std::unexpected(Error{ErrorCode::EncodeFailed, "Not implemented yet"});
}

} // namespace texloom
