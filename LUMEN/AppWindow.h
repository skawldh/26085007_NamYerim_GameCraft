#pragma once
#include <windows.h>
#include <array>

//Win32 창의 키 입력을 한 곳에서 관리
class AppWindow
{
public:
    void Create();
    void Destroy();

    void OnKeyDown(int key);

    //매 프레임 키 엣지와 눌림 상태를 샘플링
    void BeginFrame();
    bool Focused() const
    {
        return m_focused;
    }
    bool Pressed(int key) const
    {
        return m_pressed[key];
    }
    bool Held(int key) const
    {
        return m_held[key];
    }
    POINT Cursor() const;
    float Dt() const
    {
        return m_dt;
    }

private:
    std::array<bool, 256> m_pressed{};
    std::array<bool, 256> m_held{};
    std::array<bool, 256> m_keyEdges{};
    bool m_focused = false;
    long long m_lastFrame = 0;
    float m_dt = 1.0F / 120;
};
