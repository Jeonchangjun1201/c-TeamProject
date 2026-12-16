#include "pch.h"
#include "GameViewport.h"
#include "Window.h"
#include "Resource.h"
#include "Core.h"
Window::Window()
    : m_hInst(nullptr)
    , m_hWnd(nullptr)
{
}

Window::~Window()
{
}

int Window::Run(HINSTANCE hInstance, int nCmdShow)
{
    // window세팅
    m_hInst = hInstance;
    MyRegisterClass();
    Create();
    Show(nCmdShow);
    if (!GET_SINGLE(Core)->Init(m_hWnd))
    {
        ::MessageBox(m_hWnd, L"초기화 실패", L"ERROR", MB_OK);
    }
    // window(메시지 o), core(메시지 x)
    return MessageLoop();
}

ATOM Window::MyRegisterClass()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = Window::WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = m_hInst;
    wcex.hIcon = LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_MY202621WINAPIFRAMEWORK));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)::GetStockObject(WHITE_BRUSH);
    wcex.lpszMenuName = nullptr;
    wcex.lpszClassName = CLASS_NAME;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return ::RegisterClassExW(&wcex);
}
    
void Window::Create()
{
    // 중앙 띄우기
    // 창 조절
    const DWORD style = WS_OVERLAPPEDWINDOW;
    RECT work{0, 0, ::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN)};
    ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    RECT frame{};
    ::AdjustWindowRect(&frame, style, false);
    const int borderW = frame.right - frame.left, borderH = frame.bottom - frame.top;
    const auto size = GameViewport::Fit(
        std::min<int>(WINDOW_WIDTH * SCALE, work.right - work.left - borderW),
        std::min<int>(WINDOW_HEIGHT * SCALE, work.bottom - work.top - borderH));
    const int winW = size.width + borderW, winH = size.height + borderH;
    const int windowPosX = work.left + (work.right - work.left - winW) / 2;
    const int windowPosY = work.top + (work.bottom - work.top - winH) / 2;
    m_hWnd = ::CreateWindowW(CLASS_NAME, TITLE_NAME, style,
        windowPosX, windowPosY, winW, winH,
        nullptr, nullptr, m_hInst, nullptr);
  /*  int subPosX = windowPosX - windowRt.left - MAIN_OFFSET;
    int subPosY = windowPosY - windowRt.top;

    HWND hSubWnd = ::CreateWindowEx(WS_EX_NOACTIVATE, CLASS_NAME, L"", WS_POPUP,
        subPosX, subPosY, SUB_WIDTH, WINDOW_HEIGHT, m_hWnd, nullptr, m_hInst, nullptr);
    ::ShowWindow(hSubWnd, SW_SHOWNOACTIVATE);
    GET_SINGLE(Core)->SetSubHwnd(hSubWnd);*/

}

void Window::Show(int nCmdShow)
{
    ::ShowWindow(m_hWnd, nCmdShow);
}


int Window::MessageLoop()
{
    MSG msg = {};
    while (true)
    {
        // 메시지가 있으면
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == msg.message)
                break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        // 메시지가 없으면
        else
        {
            // Core야 메시지가 없으면 너가 게임 돌려
            GET_SINGLE(Core)->GameLoop();
        }
    }
    GET_SINGLE(Core)->CleanUp();
    return (int)msg.wParam;
}

LRESULT Window::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    //case WM_MOUSEHWHEEL:
    //    break;
    case WM_MOUSEWHEEL:
        m_wheelDelta += GET_WHEEL_DELTA_WPARAM(wParam);
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0); // WM_QUIT
        break;
    default:
        return ::DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
