/*=============================================================================

 File   : transform.hpp
 Desc   : Recipe に基づいてチャンネル変換を実行する

 ------------------------------------------------------------------------------

 Date   : 2026/12/07
 Author : Ushimaru Hayato

===============================================================================*/

#pragma once

#include "texloom/error.hpp"
#include "texloom/image.hpp"
#include "texloom/recipe.hpp"
#include <span>

namespace texloom
{

/// @brief 入力画像群と Recipe からチャンネル変換後の新しい Image を生成する
Result<Image> transform(std::span<const Image> inputs, const Recipe& recipe);

} // namespace texloom
