//#include "screen_capture.hpp"
//#include <winrt/Windows.Graphics.Capture.h>
//#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
//#include <iostream>
//
//namespace Capture {
//
//    ScreenCapture::ScreenCapture() {
//        CreateD3DDevice();
//    }
//
//    ScreenCapture::~ScreenCapture() {
//        Stop();
//        if (m_openglTex != 0) {
//            glDeleteTextures(1, &m_openglTex);
//        }
//    }
//
//    void ScreenCapture::CreateD3DDevice() {
//        D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };
//        D3D_FEATURE_LEVEL createdLevel;
//        HRESULT hr = D3D11CreateDevice(
//            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
//            D3D11_CREATE_DEVICE_BGRA_SUPPORT, featureLevels, 1,
//            D3D11_SDK_VERSION, &m_device, &createdLevel, &m_context
//        );
//        if (FAILED(hr)) {
//            throw std::runtime_error("Failed to create D3D11 device");
//        }
//    }
//
//    bool ScreenCapture::Start(int x, int y, int width, int height) {
//        if (m_running) return false;
//
//        m_x = x; m_y = y; m_width = width; m_height = height;
//        m_running = true;
//
//        m_thread = std::thread(&ScreenCapture::CaptureThreadMain, this);
//        return true;
//    }
//
//    void ScreenCapture::Stop() {
//        if (!m_running) return;
//        m_running = false;
//        if (m_thread.joinable()) m_thread.join();
//    }
//
//    void ScreenCapture::CaptureThreadMain() {
//        try {
//            // Get monitor
//            auto hMonitor = MonitorFromPoint({ m_x, m_y }, MONITOR_DEFAULTTONEAREST);
//            auto item = winrt::Windows::Graphics::Capture::GraphicsCaptureItem::CreateForMonitor(hMonitor);
//            m_item = item;
//
//            // Frame pool for requested region size
//            m_framePool = winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool::Create(
//                m_device,
//                winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
//                2,
//                winrt::Windows::Graphics::SizeInt32{ m_width, m_height }
//            );
//
//            m_framePool.FrameArrived({ this, &ScreenCapture::OnFrameArrived });
//
//            m_session = m_framePool.CreateCaptureSession(m_item);
//            m_session.StartCapture();
//
//            while (m_running) {
//                std::this_thread::sleep_for(std::chrono::milliseconds(10));
//            }
//
//            m_session.Close();
//            m_framePool.Close();
//        }
//        catch (const std::exception& e) {
//            std::cerr << "ScreenCapture thread error: " << e.what() << std::endl;
//        }
//    }
//
//    void ScreenCapture::OnFrameArrived(
//        winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool const& sender,
//        winrt::Windows::Foundation::IInspectable const&)
//    {
//        auto frame = sender.TryGetNextFrame();
//        if (!frame) return;
//
//        auto tex = frame.Surface().as<winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DSurface>();
//        auto d3dTex = winrt::get_native<::ID3D11Texture2D>(tex);
//
//        std::lock_guard<std::mutex> lock(m_frameMutex);
//        m_latestFrame = d3dTex;
//        m_frameAvailable = true;
//    }
//
//    GLuint ScreenCapture::DX11TextureToOpenGL(Microsoft::WRL::ComPtr<ID3D11Texture2D> texture) {
//        if (!texture) return 0;
//
//        if (m_openglTex == 0) {
//            glGenTextures(1, &m_openglTex);
//            glBindTexture(GL_TEXTURE_2D, m_openglTex);
//            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//            glBindTexture(GL_TEXTURE_2D, 0);
//        }
//
//        // Use Helpers::CreateOpenGLTextureFromDX11 if you have it
//        m_openglTex = Helpers::CreateOpenGLTextureFromDX11(texture.Get());
//        return m_openglTex;
//    }
//
//    std::optional<GLuint> ScreenCapture::GetLatestFrameTexture() {
//        std::lock_guard<std::mutex> lock(m_frameMutex);
//        if (!m_frameAvailable || !m_latestFrame) return std::nullopt;
//        return DX11TextureToOpenGL(m_latestFrame);
//    }
//
//} 
