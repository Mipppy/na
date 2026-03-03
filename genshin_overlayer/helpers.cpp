#include "helpers.hpp"
#include <GL/glew.h>
#include <string>
#include <GLFW/glfw3.h>
#include <SOIL2/soil2.h>
#include <iostream>

namespace Helpers {
    GLuint loadTextureFromFile(const std::string& filename, int& width, int& height) {
        GLuint textureID = SOIL_load_OGL_texture(
            filename.c_str(),
            SOIL_LOAD_AUTO,
            SOIL_CREATE_NEW_ID,
            SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
        );

        if (textureID == 0) {
            std::cout << "Failed to load texture: " << filename << std::endl;
            return 0;
        }

        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height);

        return textureID;
    }

    GLuint CreateOpenGLTextureFromDX11(ID3D11Texture2D* dxTexture) {
        if (!dxTexture) return 0;

        D3D11_TEXTURE2D_DESC desc;
        dxTexture->GetDesc(&desc);

        Microsoft::WRL::ComPtr<ID3D11Device> device;
        dxTexture->GetDevice(&device);

        D3D11_TEXTURE2D_DESC stagingDesc = desc;
        stagingDesc.Usage = D3D11_USAGE_STAGING;
        stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        stagingDesc.BindFlags = 0;
        stagingDesc.MiscFlags = 0;

        Microsoft::WRL::ComPtr<ID3D11Texture2D> stagingTex;
        HRESULT hr = device->CreateTexture2D(&stagingDesc, nullptr, &stagingTex);
        if (FAILED(hr)) {
            std::cerr << "Failed to create staging texture" << std::endl;
            return 0;
        }

        Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
        device->GetImmediateContext(&context);
        context->CopyResource(stagingTex.Get(), dxTexture);

        D3D11_MAPPED_SUBRESOURCE mapped;
        hr = context->Map(stagingTex.Get(), 0, D3D11_MAP_READ, 0, &mapped);
        if (FAILED(hr)) {
            std::cerr << "Failed to map staging texture" << std::endl;
            return 0;
        }

        GLuint texID = 0;
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            desc.Width,
            desc.Height,
            0,
            GL_BGRA,
            GL_UNSIGNED_BYTE,
            mapped.pData
        );

        glBindTexture(GL_TEXTURE_2D, 0);

        context->Unmap(stagingTex.Get(), 0);

        return texID;
    }
}