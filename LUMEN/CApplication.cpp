#include "CApplication.h"
#include "glc2d.h"
#include <filesystem>


CApplication g_app;

int AppUpdate()
{
    return g_app.Update();
}

int AppRender()
{
    return g_app.Render();
}

CApplication::CApplication()
{
    m_nSceneState = SCENE_BEGIN;
}

int CApplication::InitSdk()
{
    g2_InitSdk();

    g2_SetFrameMove(AppUpdate);
    g2_SetRender(AppRender);

    g2_CreateWin(
        100,
        100,
        ScreenWidth,
        ScreenHeight,
        "LUMEN"
    );

    return 0;
}

int CApplication::Init()
{
    InitSdk();

    //실행 파일 옆의 resource 폴더를 쓰기 위해 작업 폴더를 옮김
    wchar_t executable[32768]{};
    const DWORD length = GetModuleFileNameW(nullptr, executable, ARRAYSIZE(executable));
    if (length == 0 || length >= ARRAYSIZE(executable) ||
        !SetCurrentDirectoryW(std::filesystem::path(executable).parent_path().wstring().c_str()))
        return -1;

    m_game.SetBestScore(LoadBestScore());
    m_savedBest = m_game.BestScore();

    //그래픽 파일이 없으면 바로 종료. resource 폴더가 실행 파일 옆에 있는지 확인할 것
    if (!m_view.Load())
        return -1;
    m_audio.Load();
    m_window.Create();

    m_sceneBegin.Init();
    m_scenePlay.Init();
    m_sceneRoom.Init();

    m_nSceneState = SCENE_BEGIN;

    return 0;
}

int CApplication::Update()
{
    m_window.BeginFrame();

    //창에 포커스가 없으면 일시정지를 걸고 입력을 무시
    if (!m_window.Focused())
    {
        if (m_game.State() == Scene::Playing)
        {
            m_game.Update(1.0F / 120, { false, false, false, true, false, false });
            m_audio.Play(m_game.Sounds());
        }
        return 0;
    }

    if (m_window.Pressed(VK_F10))
    {
        PostMessageW(g2_GetHwnd(), WM_CLOSE, 0, 0);
        return 0;
    }
    if (m_window.Pressed(VK_ESCAPE) && m_game.State() != Scene::Playing && m_game.State() != Scene::Paused)
        PostMessageW(g2_GetHwnd(), WM_CLOSE, 0, 0);

    int nextScene = m_nSceneState;

    switch (m_nSceneState)
    {
    case SCENE_BEGIN:
        nextScene = m_sceneBegin.Step();
        break;

    case SCENE_PLAY:
        nextScene = m_scenePlay.Step();
        break;

    case SCENE_ROOM:
        nextScene = m_sceneRoom.Step();
        break;
    }

    if (m_game.BestScore() > m_savedBest && SaveBestScore(m_game.BestScore()))
        m_savedBest = m_game.BestScore();

    if (nextScene != m_nSceneState)
    {
        ChangeScene(nextScene);
    }

    return 0;
}

int CApplication::Render()
{
    switch (m_nSceneState)
    {
    case SCENE_BEGIN:
        m_sceneBegin.Render();
        break;

    case SCENE_PLAY:
        m_scenePlay.Render();
        break;

    case SCENE_ROOM:
        m_sceneRoom.Render();
        break;
    }

    return 0;
}

int CApplication::Destroy()
{
    SaveBestScore(m_game.BestScore());
    m_window.Destroy();
    m_audio.Unload();
    m_view.Unload();

    g2_DestroyWin();

    return 0;
}

void CApplication::ChangeScene(int nextScene)
{
    if (nextScene < SCENE_BEGIN || nextScene > SCENE_ROOM)
    {
        return;
    }

    m_nSceneState = nextScene;

    switch (m_nSceneState)
    {
    case SCENE_BEGIN:
        m_sceneBegin.Init();
        break;

    case SCENE_PLAY:
        m_scenePlay.Init();
        break;

    case SCENE_ROOM:
        m_sceneRoom.Init();
        break;
    }
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    if (g_app.Init() < 0)
        return 1;

    g2_SetClearColor(0xff151c24);
    g2_SetStateShow(0);
    g2_Run();

    g_app.Destroy();
    return 0;
}
