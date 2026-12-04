/*=============================================================================

 File   : image.hpp
 Desc   : 画像のデータ表現 (レイアウト) を定義します

 ------------------------------------------------------------------------------

 Date   : 2026/12/04
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/error.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace texloom
{

struct Image
{
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::vector<std::uint8_t> pixels; // 並びは行優先 R,G,B,A

    // チャンネル数
    static constexpr std::uint32_t kNumChannel = 4;

    // テクスチャの最大サイズ (とりあえずDirectX11・12の最大値を上限とする)
    static constexpr std::uint32_t kMaxDimension = 16384;

    /// @brief 全ピクセルを0埋めで確保したImageを返すファクトリ関数
    static Result<Image> create(std::uint32_t width, std::uint32_t height);

    bool empty() const noexcept { return width == 0 || height == 0 || pixels.empty(); }

    /// @brief ピクセル数を返す
    std::size_t pixel_count() const noexcept { return static_cast<std::size_t>(width) * height; }

    /// @brief 画像全体のバイト数を返す
    std::size_t byte_size() const noexcept { return pixel_count() * kNumChannel; }
};

} // namespace texloom
