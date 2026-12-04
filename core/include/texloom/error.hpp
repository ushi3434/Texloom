/*=============================================================================

 File   : error.hpp
 Desc   : エラー情報を定義

 ------------------------------------------------------------------------------

 Date   : 2026/12/04
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include <cstdint>
#include <expected>
#include <string>

namespace texloom
{

enum class ErrorCode : uint32_t
{
    FileNotFound,      // 入力ファイルが開けない
    IoError,           // 読み書きエラー
    UnsupportedFormat, // 未対応フォーマット
    DecodeFailed,
    EncodeFailed,
    InvalidRecipe,    // チャンネル指定不正・入力画像インデックス範囲外など
    DimensionMismatch // パッキング時に入力画像同士のサイズが一致しない
};

struct Error
{
    ErrorCode code;
    std::string message;
};

template <typename T> using Result = std::expected<T, Error>;

} // namespace texloom
