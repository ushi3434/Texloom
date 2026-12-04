cmake_minimum_required(VERSION 3.21)
project(TexLoom VERSION 0.1.0 LANGUAGES C CXX)


# C++20 を全ターゲットで必須にする（コンパイラ独自拡張は無効化して移植性を保つ）
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# clangd 用の compile_commands.json を生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 単一バイナリ配布のため、MSVC ランタイム (CRT) を静的リンク (/MT, /MTd) にする
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# ビルドオプション（CLI / GUI を独立して ON/OFF できるようにする）
option(TEXLOOM_BUILD_CLI "Build TexLoom CLI executable" ON)
option(TEXLOOM_BUILD_GUI "Build TexLoom GUI executable" ON)

# 警告オプションと UTF-8 対応（MSVC はデフォルトで Shift-JIS 解釈になる罠を防ぐ）
add_library(texloom_warnings INTERFACE)
if(MSVC)
    target_compile_options(texloom_warnings INTERFACE /W4 /utf-8 /permissive-)
else()
    target_compile_options(texloom_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(core)

if(TEXLOOM_BUILD_CLI)
    add_subdirectory(cli)
endif()

if(TEXLOOM_BUILD_GUI)
    add_subdirectory(gui)
endif()
