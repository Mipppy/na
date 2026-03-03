//#pragma once
//#define WIN32_LEAN_AND_MEAN
//#define NOMINMAX
//
//#include <winrt/base.h>
//#include <winrt/Windows.Foundation.h>
//#include <winrt/Windows.Graphics.Capture.h>
//#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
//#include <windows.graphics.directx.direct3d11.interop.h>
//
//#include <wrl/client.h>
//#include <d3d11.h>
//#include <thread>
//#include <mutex>
//#include <atomic>
//#include <optional>
//
//#include <GL/glew.h>
//
//namespace Capture {
//
//    class ScreenCapture {
//    public:
//        ScreenCapture();
//        ~ScreenCapture();
//
//        // Start capturing a region (x, y, width, height)
//        bool Start(int x, int y, int width, int height);
//
//        // Stop capturing
//        void Stop();
//
//        // Get OpenGL texture of the latest frame. Returns nullopt if no frame.
//        std::optional<GLuint> GetLatestFrameTexture();
//
//    private:
//        void CaptureThreadMain();
//        void CreateD3DDevice();
//        void OnFrameArrived(
//            winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool const& sender,
//            winrt::Windows::Foundation::IInspectable const&);
//
//        // Convert DX11 texture to OpenGL
//        GLuint DX11TextureToOpenGL(Microsoft::WRL::ComPtr<ID3D11Texture2D> texture);
//
//    private:
//        int m_x{ 0 }, m_y{ 0 }, m_width{ 0 }, m_height{ 0 };
//        std::atomic<bool> m_running{ false };
//        std::thread m_thread;
//
//        // DX11
//        Microsoft::WRL::ComPtr<ID3D11Device> m_device;
//        Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_context;
//
//        // WinRT capture objects
//        winrt::Windows::Graphics::Capture::GraphicsCaptureItem m_item{ nullptr };
//        winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool m_framePool{ nullptr };
//        winrt::Windows::Graphics::Capture::GraphicsCaptureSession m_session{ nullptr };
//
//        // Frame storage
//        std::mutex m_frameMutex;
//        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_latestFrame;
//        std::atomic<bool> m_frameAvailable{ false };
//
//        GLuint m_openglTex{ 0 };
//    };
//
//} // namespace Capture
