#include "AppScene.h"
#include "GameView.h"
#include "GameAudio.h"

CSceneBegin::CSceneBegin(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window)
    : m_game(game), m_view(view), m_audio(audio), m_window(window) {
}

void CSceneBegin::Init() {}

//타이틀·조작법·안내·낙하 장면의 입력을 세션에 전달
int CSceneBegin::Step()
{
    GameInput input;
    input.confirm = m_window.Pressed(VK_RETURN);
    input.jump = m_window.Pressed(VK_SPACE);
    input.pause = m_window.Pressed('P') || m_window.Pressed(VK_ESCAPE);
    input.menu = m_window.Pressed('R');
    input.help = m_window.Pressed('H');
    if (m_window.Pressed('M'))
        m_audio.Toggle();
    if (m_window.Pressed(VK_LBUTTON) && m_game.State() == Scene::Title)
    {
        const POINT point = m_window.Cursor();
        input.confirm |= point.x >= 126 && point.x <= 304 && point.y >= 330 && point.y <= 379;
        input.help |= point.x >= 320 && point.x <= 462 && point.y >= 330 && point.y <= 379;
    }
    const float dt = m_window.Dt();
    const bool action = input.confirm || input.help || input.jump || input.menu;
    m_game.Update(dt > 0 || !action ? dt : 1.0F / 120.0F, input);
    m_audio.Play(m_game.Sounds());
    //안내 장면을 지나면 플레이 장면으로 넘어감
    if (m_game.State() == Scene::Playing)
        return SCENE_PLAY;
    return SCENE_BEGIN;
}

void CSceneBegin::Render() const
{
    m_view.Draw(m_game, m_audio.Muted());
}

CScenePlay::CScenePlay(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window)
    : m_game(game), m_view(view), m_audio(audio), m_window(window) {
}

void CScenePlay::Init() {}

//진행·일시정지·구간 전환·실패 장면의 입력을 세션에 전달
int CScenePlay::Step()
{
    GameInput input;
    input.confirm = m_window.Pressed(VK_RETURN);
    input.jump = m_window.Pressed(VK_SPACE);
    input.slide = m_window.Held(VK_DOWN) || m_window.Held('S');
    input.pause = m_window.Pressed('P') || m_window.Pressed(VK_ESCAPE);
    input.menu = m_window.Pressed('R');
    input.help = m_window.Pressed('H');
    if (m_window.Pressed('M'))
        m_audio.Toggle();
    m_game.Update(m_window.Dt(), input);
    m_audio.Play(m_game.Sounds());
    //네 구간을 모두 지나면 엔딩으로 넘어감
    if (m_game.State() == Scene::Ending)
        return SCENE_ROOM;
    if (m_game.State() == Scene::Title)
        return SCENE_BEGIN;
    return SCENE_PLAY;
}

void CScenePlay::Render() const
{
    m_view.Draw(m_game, m_audio.Muted());
}

CSceneRoom::CSceneRoom(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window)
    : m_game(game), m_view(view), m_audio(audio), m_window(window) {
}

void CSceneRoom::Init() {}

//엔딩 마무리 장면을 처리
int CSceneRoom::Step()
{
    GameInput input;
    input.confirm = m_window.Pressed(VK_RETURN);
    m_game.Update(m_window.Dt(), input);
    m_audio.Play(m_game.Sounds());
    //처음으로 돌아가면 타이틀 장면으로 넘어감
    if (m_game.State() == Scene::Title)
        return SCENE_BEGIN;
    return SCENE_ROOM;
}

void CSceneRoom::Render() const
{
    m_view.Draw(m_game, m_audio.Muted());
}
