include(FetchContent)

# --- stb (stb_image / stb_image_write) ---
# stb はバージョンタグを持たないため、再現性確保のためコミットハッシュを固定する
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG        21866938dc8288aec83f31bb02e655a0d3847cd7
)
FetchContent_MakeAvailable(stb)

# サードパーティ実装を独立ターゲットに隔離する（再コンパイル回避・警告隔離・ファイルI/O封印）
add_library(texloom_stb STATIC
    src/stb_impl.cpp
)

target_include_directories(texloom_stb
    SYSTEM PUBLIC
        ${stb_SOURCE_DIR}
)

# 5フェーズ分離パイプライン徹底のため、stb側のファイルI/O関数をコンパイルレベルで除外する
target_compile_definitions(texloom_stb
    PUBLIC
        STBI_NO_STDIO
        STBI_WRITE_NO_STDIO
)

# サードパーティコード内部の警告を抑制し、自前コードの厳格な警告チェックと分離する
if(MSVC)
    target_compile_options(texloom_stb PRIVATE /w)
else()
    target_compile_options(texloom_stb PRIVATE -w)
endif()

add_library(texloom_core STATIC
    src/version.cpp
    src/image.cpp
    src/transform.cpp
    src/codec.cpp
    src/io.cpp
    src/pipeline.cpp
)

# 別名エイリアスを用意しておくと、依存側で texloom::core と書けて綺麗
add_library(texloom::core ALIAS texloom_core)

target_include_directories(texloom_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# texloom_stb を PRIVATE リンクにすることで、cli / gui から stb のヘッダが見えないよう完全隔離する
target_link_libraries(texloom_core
    PRIVATE
        texloom_stb
        texloom_warnings
)
