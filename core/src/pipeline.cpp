/*=============================================================================

 File   : pipeline.cpp
 Desc   : 画像変換パイプラインの高レベル API を実装

 ------------------------------------------------------------------------------

 Date   : 2026/12/17
 Author : Ushimaru Hayato

===============================================================================*/

#include "texloom/pipeline.hpp"
#include "texloom/io.hpp"
#include "texloom/transform.hpp"
#include <algorithm>
#include <cctype>
#include <format>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace texloom
{

Result<EncodeOptions> detect_encode_options(const std::filesystem::path& path)
{
    // EncodeOptionsに新しいフォーマットを追加した場合は、この関数も更新する必要があります
    static_assert(std::variant_size_v<EncodeOptions> == 3,
                  "Update detect_encode_options() when adding new formats to EncodeOptions");

    const auto ext_u8 = path.extension().u8string();
    std::string ext(reinterpret_cast<const char*>(ext_u8.data()), ext_u8.size());

    // 拡張子を小文字に変換
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (ext == ".png")
        return PngOptions();
    else if (ext == ".jpg" || ext == ".jpeg")
        return JpgOptions();
    else if (ext == ".tga")
        return TgaOptions();
    else
        return std::unexpected(Error{ErrorCode::UnsupportedFormat, std::format("Unsupported file extension: {}", ext)});
}

Result<Image> load_image(const std::filesystem::path& path)
{
    // パスからバイト列を読み込む
    auto raw_bytes = read_file(path);
    if (!raw_bytes)
        return std::unexpected(raw_bytes.error());

    // 読み込んだバイト列をデコードして Image を返す
    return decode(*raw_bytes);
}

Result<void> save_image(const std::filesystem::path& path, const Image& image, const EncodeOptions& options)
{
    // Imageを指定オプションでエンコードしてバイト列を取得
    auto encoded_bytes = encode(image, options);
    if (!encoded_bytes)
        return std::unexpected(encoded_bytes.error());

    // エンコードしたバイト列をファイルへ書き出す
    return write_file(path, *encoded_bytes);
}

Result<void> save_image(const std::filesystem::path& path, const Image& image)
{
    // 拡張子から自動判定して EncodeOptions を取得
    auto options = detect_encode_options(path);
    if (!options)
        return std::unexpected(options.error());

    // 取得した EncodeOptions で画像を保存
    return save_image(path, image, *options);
}

Result<void> run_pipeline(std::span<const std::filesystem::path> input_paths, const Recipe& recipe,
                          const std::filesystem::path& output_path, const EncodeOptions& options)
{
    // 入力画像を読み込み、デコードして Image を取得
    std::vector<Image> images;
    images.reserve(input_paths.size());
    for (const auto& input_path : input_paths)
    {
        auto image_result = load_image(input_path);
        if (!image_result)
            return std::unexpected(image_result.error());

        images.push_back(std::move(*image_result));
    }

    // Recipe に基づいてチャンネル変換を実行
    auto transformed_image = transform(images, recipe);
    if (!transformed_image)
        return std::unexpected(transformed_image.error());

    // 変換後の Image を指定オプションでエンコードし、ファイルへ書き出す
    return save_image(output_path, *transformed_image, options);
}

Result<void> run_pipeline(std::span<const std::filesystem::path> input_paths, const Recipe& recipe,
                          const std::filesystem::path& output_path)
{
    // 拡張子から自動判定して EncodeOptions を取得
    auto options = detect_encode_options(output_path);
    if (!options)
        return std::unexpected(options.error());

    // 取得した EncodeOptions でパイプラインを実行
    return run_pipeline(input_paths, recipe, output_path, *options);
}

} // namespace texloom
