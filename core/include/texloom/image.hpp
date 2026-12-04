/*=============================================================================

 File   : image.hpp
 Desc   : 画像のデータ表現 (レイアウト) を定義します

 ------------------------------------------------------------------------------

 Date   : 2026/12/03
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include <cstdint>
#include <vector>

namespace texloom
{

struct Image
{
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> pixels; // 並びは行優先 R,G,B,A

    // チャンネル数
    static constexpr uint32_t kNumChannel = 4;

    /// @brief 全ピクセルを0埋めで確保したImageを返すファクトリ関数
    static Image create(uint32_t _width, uint32_t _height)
    {
        return Image{_width, _height, std::vector<uint8_t>(static_cast<std::size_t>(_width) * _height * kNumChannel, 0u)};
    }

    bool empty() const noexcept { return width == 0 || height == 0 || pixels.empty(); }

    /// @brief ピクセル数を返す
    size_t pixel_count() const noexcept { return static_cast<size_t>(width) * height; }

    /// @brief 画像全体のバイト数を返す
    size_t byte_size() const noexcept { return pixel_count() * kNumChannel; }
};

} // namespace texloom
