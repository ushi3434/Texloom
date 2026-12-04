/*=============================================================================

 File   : image.cpp
 Desc   : 画像のデータ表現 (レイアウト) を定義します

 ------------------------------------------------------------------------------

 Date   : 2026/12/04
 Author : Ushimaru Hayato

===============================================================================*/

#include "texloom/image.hpp"
#include <cstddef>
#include <format>
#include <new>

namespace texloom
{

Result<Image> Image::create(std::uint32_t width, std::uint32_t height)
{
    // 不正サイズの検証
    if (width == 0 || height == 0)
        return std::unexpected(Error{ErrorCode::InvalidDimension, "Image width and height must be greater than 0"});

    if (width > kMaxDimension || height > kMaxDimension)
        return std::unexpected(
            Error{ErrorCode::InvalidDimension,
                  std::format("Image dimensions {}x{} exceed maximum allowed size {}", width, height, kMaxDimension)});

    try
    {
        return Image{width, height,
                     std::vector<std::uint8_t>(static_cast<std::size_t>(width) * height * kNumChannel, 0u)};
    }
    catch (const std::bad_alloc&)
    {
        return std::unexpected(Error{ErrorCode::OutOfMemory, "Out of memory while allocating image buffer"});
    }
}

} // namespace texloom
