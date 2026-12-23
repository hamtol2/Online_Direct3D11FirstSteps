#include "Renderer.h"
#include <Windows.h>
#include <string>
#include <cstdint>
#include <stdexcept>

// 창에서 발생하는 이벤트를 처리할 함수.
LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nShowCmd)
{
    // 창 크기.
    uint32_t width = 1280;
    uint32_t height = 800;

    // 창 만들기.
    // Register the window class.
    // 창을 등록할 때 사용할 클래스 이름.
    std::wstring className = L"D3D11 First Steps Class";

    // 창 생성에 사용할 구조체.
    WNDCLASS windowClass = {};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = hInstance;
    windowClass.lpszClassName = className.c_str();
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);

    // 창 등록.
    RegisterClass(&windowClass);

    // 창 크기 조정.
    // 창 스타일.
    DWORD style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    RECT rect = { 0, 0, static_cast<long>(width), static_cast<long>(height) };
    AdjustWindowRect(&rect, style, FALSE);

    // 창 크기.
    int windowWidth = rect.right - rect.left;
    int windowHeight = rect.bottom - rect.top;

    // 창 위치(화면 가운데).
    int xPosition = (GetSystemMetrics(SM_CXSCREEN) - windowWidth) / 2;
    int yPosition = (GetSystemMetrics(SM_CYSCREEN) - windowHeight) / 2;

    // Create the window.

    HWND window = CreateWindow(
        className.c_str(),                     // Window class
        L"Direct3D 11 첫걸음",    // Window text
        style,            // Window style

        // position and size
        xPosition, yPosition, 
        windowWidth, windowHeight, 
        nullptr,       // Parent window    
        nullptr,       // Menu
        hInstance,  // Instance handle
        nullptr        // Additional application data
    );

    if (window == nullptr)
    {
        return 0;
    }

    // 창 보이기.
    ShowWindow(window, nShowCmd);

    // 게임루프.
    MSG message = {};

    try
    {
        // 렌더러 객체 생성.
        Renderer renderer(window, width, height);

        while (message.message != WM_QUIT)
        {
            // 창 메시지 처리.
            if (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&message);
                DispatchMessage(&message);
            }
            // 그 외의 처리 (그래픽스 처리).
            else
            {
                renderer.Render();
            }
        }
    }
    catch (const std::exception&)
    {
        return -1;
    }

    // 프로그램 종료.
    return static_cast<int>(message.wParam);
}

LRESULT WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    // 메시지 처리.
    switch (message)
    {
        // 키입력 이벤트 처리.
    case WM_KEYDOWN:
    {
        // ESC키가 눌리면.
        if (wparam == VK_ESCAPE)
        {
            // 창 제거.
            DestroyWindow(window);
            return 0;
        }

        // 1/2/3/a/f 키에 따라서 입력 처리.
        if (Renderer::IsValid())
        {
            if (wparam == '1')
            {
                Renderer::Get().SetRasterMode(RasterMode::CullBack);
            }

            else if (wparam == '2')
            {
                Renderer::Get().SetRasterMode(RasterMode::CullNone);
            }

            else if (wparam == '3')
            {
                Renderer::Get().SetRasterMode(RasterMode::WireFrame);
            }

            else if (wparam == 'F')
            {
                Renderer::Get().ToggleFilter();
            }

            else if (wparam == 'A')
            {
                Renderer::Get().ToggleAddressMode();
            }
        }

    }
    return 0;

    // 창 제거 이벤트 처리.
    case WM_DESTROY:
    {
        // 프로그램 종료 이벤트 발행.
        PostQuitMessage(0);
    }
    return 0;
    }

    // 나머지 이벤트는 기본 처리.
    return DefWindowProc(window, message, wparam, lparam);
}
