#include "AppWindow.h"
#include "glc2d.h"
#include "GameSession.h"
#include <algorithm>

namespace
{
    AppWindow* appWindow = nullptr;
    WNDPROC windowProcedure = nullptr;

    LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
    {
        if (message == WM_KEYDOWN && wParam < 256 && (lParam & (1LL << 30)) == 0 && appWindow)
            appWindow->OnKeyDown(static_cast<int>(wParam));
        if (message == WM_LBUTTONDOWN && appWindow)
            appWindow->OnKeyDown(VK_LBUTTON);
        return CallWindowProcW(windowProcedure, window, message, wParam, lParam);
    }
}

void AppWindow::OnKeyDown(int key)
{
    if (key >= 0 && key < 256)
        m_keyEdges[key] = true;
}

//프레임워크 창에 키 엣지를 잴 프로시저를 설치
void AppWindow::Create()
{
    appWindow = this;
    windowProcedure = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(g2_GetHwnd(), GWLP_WNDPROC,
        reinterpret_cast<LONG_PTR>(WindowProcedure)));
}

void AppWindow::Destroy()
{
    appWindow = nullptr;
}

//매 프레임 키 엣지와 눌림 상태를 샘플링하고, 실제 경과 시간을 재서 게임 속도가 모니터 주사율과 무관하게 일정해지도록 함
void AppWindow::BeginFrame()
{
    const long long now = g2_TimeGetTime();
    m_dt = static_cast<float>(std::clamp((now - m_lastFrame) / 1000.0, 0.0, 0.05));
    m_lastFrame = now;
    m_focused = GetForegroundWindow() == g2_GetHwnd();
    for (int key = 0; key < 256; ++key)
    {
        const bool down = (GetAsyncKeyState(key) & 0x8000) != 0;
        m_pressed[key] = m_focused && (m_keyEdges[key] || (down && !m_held[key]));
        m_keyEdges[key] = false;
        m_held[key] = down;
    }
}

POINT AppWindow::Cursor() const
{
    POINT point{};
    RECT client{};
    const HWND window = g2_GetHwnd();
    if (!GetCursorPos(&point) || !ScreenToClient(window, &point) ||
        !GetClientRect(window, &client) || !PtInRect(&client, point))
        return POINT{ -1, -1 };

    point.x = MulDiv(point.x, ScreenWidth, client.right - client.left);
    point.y = MulDiv(point.y, ScreenHeight, client.bottom - client.top);
    return point;
}
