#pragma once
#include "GameSession.h"
#include "AppWindow.h"

enum { SCENE_BEGIN = 0, SCENE_PLAY = 1, SCENE_ROOM = 2, SCENE_COUNT = 3 };

class GameView;
class GameAudio;

//시작부 장면 묶음: 타이틀·조작법·안내·낙하
class CSceneBegin
{
public:
    CSceneBegin(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window);
    void Init();
    int Step();
    void Render() const;

private:
    GameSession& m_game;
    GameView& m_view;
    GameAudio& m_audio;
    AppWindow& m_window;
};

//플레이 장면 묶음: 진행·일시정지·구간 전환·실패
class CScenePlay
{
public:
    CScenePlay(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window);
    void Init();
    int Step();
    void Render() const;

private:
    GameSession& m_game;
    GameView& m_view;
    GameAudio& m_audio;
    AppWindow& m_window;
};

//엔딩 장면 묶음: 마무리
class CSceneRoom
{
public:
    CSceneRoom(GameSession& game, GameView& view, GameAudio& audio, AppWindow& window);
    void Init();
    int Step();
    void Render() const;

private:
    GameSession& m_game;
    GameView& m_view;
    GameAudio& m_audio;
    AppWindow& m_window;
};
