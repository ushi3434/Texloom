add_executable(texloom
    src/main.cpp
)

target_link_libraries(texloom
    PRIVATE
        texloom::core
        texloom_warnings
)
