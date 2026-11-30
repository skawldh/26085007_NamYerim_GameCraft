#pragma once
#include "GameSession.h"
#include "GameView.h"
#include "GameAudio.h"
#include "AppWindow.h"
#include "AppScene.h"
#include "BestScore.h"

class CApplication
{
public:
    CApplication();
    int InitSdk();
    int Init();
    int Update();
    int Render();
    int Destroy();
    int GetSceneState() const
    {
        return m_nSceneState;
    }

private:
    void ChangeScene(int nextScene);

    GameSession m_game;
    GameView m_view;
    GameAudio m_audio;
    AppWindow m_window;
    CSceneBegin m_sceneBegin{ m_game, m_view, m_audio, m_window };
    CScenePlay m_scenePlay{ m_game, m_view, m_audio, m_window };
    CSceneRoom m_sceneRoom{ m_game, m_view, m_audio, m_window };
    int m_nSceneState = SCENE_BEGIN;
    int m_savedBest = 0;
};

extern CApplication g_app;
