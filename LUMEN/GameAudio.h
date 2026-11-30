#pragma once
#include "GameSession.h"
#include <array>
#include <vector>

class GameAudio
{
public:
    bool Load();
    void Unload();
    void Play(const std::vector<Sound>& events);
    void Toggle();
    bool Muted() const
    {
        return m_muted;
    }

private:
    std::array<int, 10> m_effects{ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    int m_ambient = -1;
    bool m_muted = false;
};
