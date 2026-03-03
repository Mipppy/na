#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h> 
#include <imgui.h>

namespace Overlay {
    extern GLFWwindow* Window;
    extern ImGuiIO* IO;
    extern GLFWmonitor* mainMonitor;
    extern const GLFWvidmode* monitorVideoMode;

    void Init();
    void Shutdown();
    void MainLoop();
}