/*=============================================================================

 File   : recipe.hpp
 Desc   : 画像の変換を定義する

 ------------------------------------------------------------------------------

 Date   : 2026/12/04
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/image.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <variant>

namespace texloom
{

enum class Channel : std::uint8_t
{
    R = 0,
    G = 1,
    B = 2,
    A = 3
};

/// @brief 入力画像の指定チャンネルを参照するソース
struct InputChannel
{
    std::uint32_t input_index = 0;
    Channel channel = Channel::R;
};

/// @brief 固定値 (0〜255) で埋める定数ソース
struct ConstantChannel
{
    std::uint8_t value = 0;
};

/// @brief 出力チャンネルに割り当てる値のソース (入力画像または固定値)
using ChannelSource = std::variant<InputChannel,ConstantChannel>;

} // namespace texloom
