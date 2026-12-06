/*=============================================================================

 File   : recipe.hpp
 Desc   : 画像の変換フォーマットを定義する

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
using ChannelSource = std::variant<InputChannel, ConstantChannel>;

/// @brief 出力画像の 1 チャンネルに対する変換ルール (ソースと加工オプション)
struct ChannelMapping
{
    ChannelSource source = ConstantChannel{0};

    // ChannelSource から取り出した 8bit 値（0〜255）を出力前に反転するかどうか
    bool invert = false;

    ChannelMapping& from_slot(std::uint32_t slot_index, Channel channel)
    {
        *this = ChannelMapping{.source = InputChannel{slot_index, channel}};
        return *this;
    }

    ChannelMapping& from_constant(std::uint8_t value)
    {
        *this = ChannelMapping{.source = ConstantChannel{value}};
        return *this;
    }

    ChannelMapping& inverted(bool enabled = true)
    {
        invert = enabled;
        return *this;
    }
};

struct Recipe
{
    std::array<ChannelMapping, Image::kNumChannel> channels = {{
        ChannelMapping{.source = InputChannel{0, Channel::R}},
        ChannelMapping{.source = InputChannel{0, Channel::G}},
        ChannelMapping{.source = InputChannel{0, Channel::B}},
        ChannelMapping{.source = InputChannel{0, Channel::A}}
    }};

    ChannelMapping& operator[](Channel ch){ return channels[static_cast<std::size_t>(ch)];}
    ChannelMapping& r() { return (*this)[Channel::R]; }
    ChannelMapping& g() { return (*this)[Channel::G]; }
    ChannelMapping& b() { return (*this)[Channel::B]; }
    ChannelMapping& a() { return (*this)[Channel::A]; }

    const ChannelMapping& operator[](Channel ch) const { return channels[static_cast<std::size_t>(ch)];}
    const ChannelMapping& r() const { return (*this)[Channel::R]; }
    const ChannelMapping& g() const { return (*this)[Channel::G]; }
    const ChannelMapping& b() const { return (*this)[Channel::B]; }
    const ChannelMapping& a() const { return (*this)[Channel::A]; }
};

} // namespace texloom
