#include "GameAudio.h"
#include "glc2d.h"
#include <array>
#include <string>

//효과음 10종과 배경음을 불러오고, 하나라도 실패하면 false를 반환
bool GameAudio::Load()
{
    constexpr std::array<const char*, 10> names
    { "jump", "double_jump", "slide", "collect_0","collect_1", 
      "collect_2", "collect_3", "hit", "transition", "finish" };
    bool complete = true;
    for (int index = 0; index < 10; ++index)
    {
        const std::string path = std::string("resource/sound/") + names[index] + ".wav";
        m_effects[index] = g2_SoundLoad(path.c_str());
        complete = complete && m_effects[index] >= 0;
    }
    m_ambient = g2_SoundLoad("resource/sound/ambient.wav");
    if (m_ambient >= 0)
        g2_SoundPlay(m_ambient, true);
    return complete && m_ambient >= 0;
}

//세션에서 발생한 사운드 이벤트를 실제 재생으로 옮김
void GameAudio::Play(const std::vector<Sound>& events)
{
    if (m_muted)
        return;
    for (Sound sound : events)
    {
        const int id = m_effects[static_cast<size_t>(sound)];
        if (id < 0)
            continue;
        g2_SoundStop(id);
        g2_SoundReset(id);
        g2_SoundPlay(id, false);
    }
}

//소리 켬/끔 전환. 끄는 중이면 재생 중인 모든 소리를 멈춤
void GameAudio::Toggle()
{
    m_muted = !m_muted;
    if (m_muted)
    {
        if (m_ambient >= 0)
            g2_SoundStop(m_ambient);
        for (int id : m_effects)
            if (id >= 0)
                g2_SoundStop(id);
    }
    else if (m_ambient >= 0)
    {
        g2_SoundPlay(m_ambient, true);
    }
}

void GameAudio::Unload()
{
    for (int& id : m_effects)
    {
        if (id >= 0)
        {
            g2_SoundStop(id);
            g2_SoundRelease(id);
        }
        id = -1;
    }
    if (m_ambient >= 0)
    {
        g2_SoundStop(m_ambient);
        g2_SoundRelease(m_ambient);
    }
    m_ambient = -1;
}
