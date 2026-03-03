#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>
#include <d3d11.h>
#include <wrl/client.h>


namespace Helpers {
	extern GLuint loadTextureFromFile(const std::string& filePath, int &width, int &height);
	extern GLuint CreateOpenGLTextureFromDX11(ID3D11Texture2D* dxTexture);
}