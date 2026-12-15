/*=============================================================================

 File   : codec.hpp
 Desc   : エンコード・デコード処理を定義

 ------------------------------------------------------------------------------

 Date   : 2026/12/14
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/error.hpp"
#include "texloom/image.hpp"
#include "texloom/types.hpp"
#include <span>
#include <variant>
#include <vector>

namespace texloom
{

// JPEG, PNG, TGAのエンコードオプション
struct PngOptions
{
};

struct JpgOptions
{
    int quality = 90;
};

struct TgaOptions
{
};

// エンコード・デコードオプションの型
using EncodeOptions = std::variant<PngOptions, JpgOptions, TgaOptions>;

/// @brief 画像をデコードする
/// @param data デコードする画像データ
/// @return デコード結果のImageオブジェクト
Result<Image> decode(std::span<const Byte> data);

/// @brief 画像をエンコードする
/// @param image エンコードするImageオブジェクト
/// @param options エンコードオプション
/// @return エンコード結果のバイト列
/// @note optionsの型は、PngOptions, JpgOptions, TgaOptionsのいずれかである必要があります
Result<std::vector<Byte>> encode(const Image& image, const EncodeOptions& options = PngOptions{});

} // namespace texloom
