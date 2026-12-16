/*=============================================================================

 File   : io.hpp
 Desc   : ファイルのバイナリ読み書き処理を定義

 ------------------------------------------------------------------------------

 Date   : 2026/12/16
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/error.hpp"
#include "texloom/types.hpp"
#include <filesystem>
#include <span>
#include <vector>

namespace texloom
{

/// @brief ファイルを読み込む
/// @param path 読み込むファイルのパス
/// @return 読み込んだファイルのバイト列
Result<std::vector<Byte>> read_file(const std::filesystem::path& path);

/// @brief ファイルに書き込む
/// @details フォルダが存在しない場合は自動で作成します
/// @param path 書き込むファイルのパス
/// @param data 書き込むデータ
Result<void> write_file(const std::filesystem::path& path, std::span<const Byte> data);

} // namespace texloom
