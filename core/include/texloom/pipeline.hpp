/*=============================================================================

 File   : pipeline.hpp
 Desc   : 画像変換パイプラインの高レベル API を定義

 ------------------------------------------------------------------------------

 Date   : 2026/12/17
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/codec.hpp"
#include "texloom/error.hpp"
#include "texloom/image.hpp"
#include "texloom/recipe.hpp"
#include <filesystem>
#include <span>

namespace texloom
{

/// @brief 出力ファイルパスの拡張子から対応する EncodeOptions を出力する
Result<EncodeOptions> detect_encode_options(const std::filesystem::path& path);

/// @brief ファイルから画像を読み込み、デコードして Image を返す (Read + Decode)
Result<Image> load_image(const std::filesystem::path& path);

/// @brief Image を指定オプションでエンコードし、ファイルへ書き出す (Encode + Write)
Result<void> save_image(const std::filesystem::path& path, const Image& image, const EncodeOptions& options);

/// @brief Image を拡張子から自動判定したフォーマットでファイルへ書き出す (Encode + Write)
Result<void> save_image(const std::filesystem::path& path, const Image& image);

/// @brief 入力ファイル群から変換・書き出しまで 5 フェーズを一括実行する (フォーマット明示指定)
Result<void> run_pipeline(std::span<const std::filesystem::path> input_paths, const Recipe& recipe,
                          const std::filesystem::path& output_path, const EncodeOptions& options);

/// @brief 入力ファイル群から変換・書き出しまで 5 フェーズを一括実行する (拡張子から自動判定)
Result<void> run_pipeline(std::span<const std::filesystem::path> input_paths, const Recipe& recipe,
                          const std::filesystem::path& output_path);

} // namespace texloom
