/*=============================================================================

 File   : main.cpp
 Desc   : メイン関数 (エントリポイント)

 ------------------------------------------------------------------------------

 Date   : 2026/12/03
 Author : Ushimaru Hayato

===============================================================================*/

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "texloom/version.hpp"
#include <GLFW/glfw3.h>

GLFWwindow *pWindow;
ImGuiContext *pImGuiContext;

bool initGL();
bool initImGui();

void uninitGL();
void uninitImGui();

int main()
{
    bool result;

    result = initGL();
    if(!result) return 1;

    result = initImGui();
    if(!result) return 1;

    while (!glfwWindowShouldClose(pWindow))
    {
        glfwPollEvents();

        // フレーム開始
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("TexLoom");
        std::string_view v = texloom::version();
        ImGui::Text("TexLoom v%.*s", static_cast<int>(v.size()), v.data());
        ImGui::End();

        ImGui::Render();

        int width, height;
        glfwGetFramebufferSize(pWindow, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.1f,0.1f,0.12f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(pWindow);
    }

    uninitImGui();
    uninitGL();

    return 0;
}

bool initGL()
{
    int result = glfwInit();
    if (result == GLFW_FALSE)
        return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    pWindow = glfwCreateWindow(1280, 720, "TexLoom", nullptr, nullptr);

    glfwMakeContextCurrent(pWindow);
    glfwSwapInterval(1);

    return true;
}

bool initImGui()
{
    if(!pWindow) return false;

    IMGUI_CHECKVERSION();
    pImGuiContext = ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(pWindow, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    return true;
}

void uninitGL()
{
    if(!pWindow) return;

    glfwDestroyWindow(pWindow);
    glfwTerminate();
}

void uninitImGui()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
