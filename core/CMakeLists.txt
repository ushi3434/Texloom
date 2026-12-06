add_library(texloom_core STATIC
    src/version.cpp
    src/image.cpp
    src/transform.cpp
)

# 別名エイリアスを用意しておくと、依存側で texloom::core と書けて綺麗
add_library(texloom::core ALIAS texloom_core)

target_include_directories(texloom_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(texloom_core
    PRIVATE
        texloom_warnings
)
