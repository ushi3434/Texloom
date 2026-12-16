/*=============================================================================

 File   : io.cpp
 Desc   : ファイルのバイナリ読み書き処理を実装

 ------------------------------------------------------------------------------

 Date   : 2026/12/16
 Author : Ushimaru Hayato

===============================================================================*/

#include "texloom/io.hpp"
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <new>
#include <string>
#include <system_error>

namespace texloom
{

namespace
{
std::string path_to_utf8(const std::filesystem::path& path)
{
    const auto u8 = path.u8string();
    return std::string(reinterpret_cast<const char*>(u8.data()), u8.size());
}
} // namespace

Result<std::vector<Byte>> read_file(const std::filesystem::path& path)
{
    std::error_code ec;

    // ファイルが存在するかどうかチェック
    {
        const bool exists = std::filesystem::exists(path, ec);

        // 権限エラーとかでファイルの存在確認ができなかった場合はエラーを返す
        if (ec)
            return std::unexpected(
                Error{ErrorCode::IoError, std::format("Failed to check file existence: {}", path_to_utf8(path))});

        // ファイルが存在しない場合はエラーを返す
        if (!exists)
            return std::unexpected(
                Error{ErrorCode::FileNotFound, std::format("File not found: {}", path_to_utf8(path))});
    }

    // ファイルがディレクトリの場合はエラーを返す
    {
        const bool is_dir = std::filesystem::is_directory(path, ec);
        if (ec)
            return std::unexpected(
                Error{ErrorCode::IoError, std::format("Failed to check if path is directory: {}", path_to_utf8(path))});

        if (is_dir)
            return std::unexpected(
                Error{ErrorCode::InvalidInput, std::format("Path is a directory: {}", path_to_utf8(path))});
    }

    // ファイルを開く
    std::ifstream file(path, std::ios::binary);

    // ファイルが開けなかった場合はエラーを返す
    if (!file)
        return std::unexpected(Error{ErrorCode::IoError, std::format("Failed to open file: {}", path_to_utf8(path))});

    std::vector<Byte> buffer;

    // ファイルサイズを取得
    const auto file_size = std::filesystem::file_size(path, ec);
    if (ec)
        return std::unexpected(
            Error{ErrorCode::IoError, std::format("Failed to get file size: {}", path_to_utf8(path))});

    if (file_size == 0)
        return buffer;

    // バッファの領域を確保
    try
    {
        buffer.resize(static_cast<std::size_t>(file_size));
    }
    // メモリ不足が発生した場合はエラーを返す
    catch (const std::bad_alloc&)
    {
        return std::unexpected(Error{ErrorCode::OutOfMemory, "Out of memory while reading file"});
    }

    file.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(file_size));

    // ファイルの読み込みに失敗した場合はエラーを返す
    if (!file || file.gcount() != static_cast<std::streamsize>(file_size))
        return std::unexpected(Error{ErrorCode::IoError, std::format("Failed to read file: {}", path_to_utf8(path))});

    return buffer;
}

Result<void> write_file(const std::filesystem::path& path, std::span<const Byte> data)
{
    if (path.empty())
        return std::unexpected(Error{ErrorCode::InvalidInput, "Output file path must not be empty"});

    // 親ディレクトリが存在しない場合は自動で作成する
    const auto parent = path.parent_path();
    if (!parent.empty())
    {
        std::error_code ec;
        std::filesystem::create_directories(parent, ec);
        if (ec)
            return std::unexpected(
                Error{ErrorCode::IoError, std::format("Failed to create parent directory: {}", path_to_utf8(parent))});
    }

    // バイナリ・上書きモードで開く
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file)
        return std::unexpected(
            Error{ErrorCode::IoError, std::format("Failed to open file for writing: {}", path_to_utf8(path))});

    if (!data.empty())
        file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));

    // バッファをディスクへ吐き出して最終的な書き込み成否を確認する
    file.flush();
    if (!file)
        return std::unexpected(
            Error{ErrorCode::IoError, std::format("Failed to write file: {}", path_to_utf8(path))});

    return {};
}

} // namespace texloom
