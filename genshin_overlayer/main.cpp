#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <stdio.h>
#include <GLFW/glfw3.h> 
#include "overlay.hpp"


int main() {
    if (!glfwInit()) return 1; 
    
    Overlay::Init();
    Overlay::MainLoop();
    Overlay::Shutdown();

    return 0;
}