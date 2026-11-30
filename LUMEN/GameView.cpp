#include "GameView.h"
#include "GameSession.h"
#include "glc2d.h"
#include <cwchar>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace
{
    constexpr RECT ThornsArt{ 131, 214, 1651, 703 };
    constexpr RECT HawkArt{ 233, 0, 1309, 925 };
    constexpr RECT MailboxArt{ 191, 56, 1074, 1138 };
    //스크롤되는 배경층의 마지막 줄이 지면과 맞닿도록 기준선을 맞춤
    constexpr std::array<float, StageCount> SceneryBaseline{ 828, 941, 727, 941 };

    constexpr DWORD Ink = 0xff141c26, Paper = 0xfff1eee5, Muted = 0xffb5c4c8, Light = 0xffffdf9e;

    //0~1 불투명도를 ARGB 색으로 변환
    DWORD Alpha(float opacity, DWORD rgb = 0x00ffffff)
    {
        return (static_cast<DWORD>(std::clamp(opacity, 0.0F, 1.0F) * 255) << 24) | (rgb & 0x00ffffff);
    }

    //아틀라스의 64x64 타일을 원하는 크기로 늘려 그림
    void Shape(int atlas, long tile, float x, float y, float w, float h, DWORD color)
    {
        if (w <= 0 || h <= 0)
            return;
        const RECT source{ tile * 64, 0, (tile + 1) * 64, 64 };
        const VEC2 position{ x, y }, scale{ w / 64, h / 64 };
        g2_Draw2D(atlas, &source, &position, &scale, nullptr, 0, color);
    }
}

bool GameView::Load()
{
    m_shapes = g2_TextureLoad("resource/shapes.png", 0);
    m_player = g2_TextureLoad("resource/image/player_run.png", 0);
    m_mailbox = g2_TextureLoad("resource/image/mailbox.png", 0);
    m_tree = g2_TextureLoad("resource/image/tree.png", 0);
    constexpr std::array<const char*, 8> paths{
        "thorns", "smoke", "scrap", "sign", "hawk", "shard", "trap", "umbrella" };
    for (size_t i = 0; i < paths.size(); ++i)
    {
        const std::string path = std::string("resource/image/") + paths[i] + ".png";
        m_objects[i] = g2_TextureLoad(path.c_str(), 0);
    }
    for (int i = 0; i < StageCount; ++i)
    {
        char path[100]{};
        std::snprintf(path, sizeof path, "resource/image/sky_%d.png", i + 1);
        m_skies[i] = g2_TextureLoad(path, 0);
        std::snprintf(path, sizeof path, "resource/image/scenery_%d.png", i + 1);
        m_scenery[i] = g2_TextureLoad(path, 0);
    }
    m_logoFont = g2_FontCreate("Georgia", 52);
    return m_shapes >= 0 && m_player >= 0 && m_mailbox >= 0 && m_tree >= 0 &&
        m_logoFont >= 0 && m_smallFont.Load() && m_bodyFont.Load() && m_titleFont.Load() &&
        std::all_of(m_skies.begin(), m_skies.end(), [](int id) { return id >= 0; }) &&
        std::all_of(m_scenery.begin(), m_scenery.end(), [](int id) { return id >= 0; }) &&
        std::all_of(m_objects.begin(), m_objects.end(), [](int id) { return id >= 0; });
}

void GameView::Unload()
{
    m_titleFont.Unload();
    m_bodyFont.Unload();
    m_smallFont.Unload();
    for (int id : m_skies)
        if (id >= 0)
            g2_TextureRelease(id);
    for (int id : m_scenery)
        if (id >= 0)
            g2_TextureRelease(id);
    for (int id : m_objects)
        if (id >= 0)
            g2_TextureRelease(id);
    for (int id : {m_shapes, m_player, m_mailbox, m_tree})
        if (id >= 0)
            g2_TextureRelease(id);
    m_skies.fill(-1);
    m_scenery.fill(-1);
    m_objects.fill(-1);
    m_shapes = m_player = m_mailbox = m_tree = -1;
}

void GameView::Rect(float x, float y, float w, float h, unsigned long color) const
{
    Shape(m_shapes, 0, x, y, w, h, color);
}

void GameView::Oval(float x, float y, float w, float h, unsigned long color) const
{
    Shape(m_shapes, 1, x, y, w, h, color);
}

void GameView::Diamond(float x, float y, float w, float h, unsigned long color) const
{
    Shape(m_shapes, 2, x, y, w, h, color);
}

void GameView::Text(const KoreanFont& font, long x, long y, const wchar_t* text, unsigned long color) const
{
    font.Draw(x, y, text, color);
}

void GameView::Sprite(int texture, float x, float y, float w, float h, unsigned long color, const RECT* source) const
{
    const VEC2 position{ x, y };
    const float width = source ? float(source->right - source->left) : float(g2_TextureWidth(texture));
    const float height = source ? float(source->bottom - source->top) : float(g2_TextureHeight(texture));
    const VEC2 scale{ w / width, h / height };
    g2_Draw2D(texture, source, &position, &scale, nullptr, 0, color, m_monochrome);
}

//하늘과 스크롤 배경, 별을 그려 구간 배경을 완성
void GameView::Background(const GameSession& game, int stage, float opacity) const
{
    Sprite(m_skies[stage], 0, 0, ScreenWidth, ScreenHeight, Alpha(opacity));
    const float offset = std::fmod(game.Distance() * 0.23F, float(ScreenWidth));
    const float skyline = stage == 2 ? 1 - std::clamp((game.StageProgress() - 0.55F) * 2.2F, 0.0F, 1.0F) : 1;
    const float sceneryY = GroundY - SceneryBaseline[stage] * ScreenHeight / g2_TextureHeight(m_scenery[stage]);
    for (int i = 0; i < 2; ++i)
        Sprite(m_scenery[stage], i * float(ScreenWidth) - offset, sceneryY, ScreenWidth, ScreenHeight, Alpha(opacity * skyline));

    const float nearOffset = std::fmod(game.Distance() * 0.55F, 300.0F);
    if (stage >= 2)
    {
        const float trees = stage == 3 ? opacity : opacity * std::clamp((game.StageProgress() - 0.45F) * 2, 0.0F, 1.0F);
        for (int i = -1; i < 5; ++i)
            Sprite(m_tree, i * 300.0F - nearOffset, 191, 170, 235, Alpha(trees));
    }
    const float light = (std::min)(game.StageShards() / 36.0F, 1.0F) * 0.1F * opacity;
    Rect(0, 0, ScreenWidth, GroundY, Alpha(light, 0x00ffe1b5));
    for (int i = 0; i < 24; ++i)
    {
        const float x = std::fmod(1020 + i * 139.0F - std::fmod(game.Distance() * 0.12F, 1020.0F), 1020.0F);
        const float y = 135 + float(i * 73 % 265) + 7 * std::sin(game.Elapsed() + i);
        Oval(x, y, 3, 3, Alpha(0.4F * opacity, stage == 3 ? 0x00fff2b4 : 0x00bdcbc8));
    }
}

//지면과 장애물, 빛을 배치해 코스를 그림
void GameView::Course(const GameSession& game) const
{
    constexpr std::array<DWORD, 4> soil{ 0xff1b2027, 0xff24373a, 0xff343a50, 0xff90ad83 };
    constexpr std::array<DWORD, 4> edge{ 0xff62686d, 0xff608d85, 0xff839798, 0xffdef0bd };
    const int stage = game.Stage();
    Rect(0, GroundY, ScreenWidth, ScreenHeight - GroundY, m_monochrome ? 0xff31363a : soil[stage]);
    Rect(0, GroundY, ScreenWidth, 4, m_monochrome ? 0xff7d8285 : edge[stage]);
    const float offset = std::fmod(game.Distance(), 72.0F);
    for (int i = 0; i < 15; ++i)
        Rect(i * 72.0F - offset, GroundY + 18 + (i % 2) * 8, 36, 2, Alpha(0.2F, 0x00d6d7b5));

    if (game.StageProgress() > 0.94F)
    {
        const float x = game.ScreenX(game.StageLength() + 110);
        Rect(x - 4, GroundY - 168, 88, 168, Light);
        Rect(x + 3, GroundY - 161, 74, 161, Ink);
        Oval(x + 45, GroundY - 340, 80, 80, 0x10fff4b0);
    }

    int flyingIndex = 0;
    for (const Hazard& hazard : game.Hazards())
    {
        const float x = game.ScreenX(hazard.x);
        if (hazard.kind == HazardKind::Flying)
            ++flyingIndex;
        if (x + hazard.width < -40 || x > ScreenWidth + 40)
            continue;
        switch (hazard.kind)
        {
        case HazardKind::Ground:
            Sprite(m_objects[stage == 2 ? 2 : stage == 3 ? 6 : 0], x, GroundY - 40, hazard.width, 42,
                0xffffffff, stage < 2 ? &ThornsArt : nullptr);
            break;
        case HazardKind::Ceiling:
            Sprite(m_objects[1], x, GroundY - 126, hazard.width, 95);
            break;
        case HazardKind::Flying:
            if (stage == 2)
            {
                if (flyingIndex % 2 == 0)
                    Sprite(m_objects[7], x, GroundY - 126, hazard.width, 95, 0xc0ffffff);
                else
                    Sprite(m_objects[3], x, GroundY - 126, hazard.width, 95);
            }
            else
            {
                const float flap = std::sin(game.Elapsed() * 13);
                Sprite(m_objects[4], x, GroundY - 116 + flap * 4, hazard.width, 80, 0xffffffff, &HawkArt);
            }
            break;
        case HazardKind::Pit:
            Rect(x, GroundY, hazard.width, ScreenHeight - GroundY, stage == 1 ? 0xffa84632 : 0xff253d3b);
            if (stage == 1)
            {
                Rect(x, GroundY, hazard.width, 5, 0xffffb466);
                for (int i = 0; i < 10; ++i)
                    Oval(x + 10 + i * hazard.width / 10, GroundY + 14 + 7 * std::sin(game.Elapsed() * 3 + i),
                        18, 5, 0xffe97a4b);
            }
            else
            {
                Rect(x, GroundY, hazard.width, 4, 0xff557e67);
                Diamond(x + 13, GroundY + 25, 20, 88, 0xff1b302e);
                Diamond(x + hazard.width - 35, GroundY + 20, 24, 95, 0xff1b302e);
            }
            break;
        }
    }
    for (const Shard& shard : game.ShardsInStage())
    {
        const float x = game.ScreenX(shard.x);
        if (shard.collected || x < -30 || x > ScreenWidth + 30)
            continue;
        const float y = shard.y + 3 * std::sin(game.Elapsed() * 4 + shard.x);
        Oval(x - 20, y - 20, 40, 40, 0x29ffe8ab);
        Sprite(m_objects[5], x - 11, y - 16, 22, 32);
    }
    for (const Spark& spark : game.Sparks())
        Diamond(game.ScreenX(spark.x) - 3, spark.y - 3, 6, 6, Alpha(spark.life * 2, Light));
}

//달리기 애니메이션과 늘어나는 효과를 적용해 플레이어를 그림
void GameView::Player(const GameSession& game, float x, float feet, float size) const
{
    const bool animated = game.State() != Scene::Paused && game.State() != Scene::Failed;
    const float clock = game.State() == Scene::Ending || game.State() == Scene::Title
        ? game.Elapsed() * 8 : game.Distance() * 0.055F;
    const int frame = game.Sliding() ? 0 : (animated ? int(clock) % 4 : 0);
    const float bob = game.Grounded() && !game.Sliding() && animated ? 2.5F * std::sin(clock * 1.6F) : 0;
    const float w = game.PlayerWidth() * (1 - game.Stretch()) * size;
    const float h = (game.PlayerHeight() * (1 + game.Stretch()) + bob) * size;
    Oval(x - w * 0.45F, feet - 3, w * 0.9F, 7, 0x40000000);
    constexpr std::array<RECT, 4> frames{ {
        {12, 85, 540, 600},
        {548, 85, 1076, 600},
        {1100, 85, 1628, 600},
        {1634, 85, 2162, 600}
    } };
    constexpr std::array<DWORD, 4> colors{
        0x80e0e3df, 0xccb6e8d8, 0xffdfc9e5, 0xffffefc5
    };
    Sprite(m_player, x - w / 2, feet - h, w, h,
        colors[game.Stage()], &frames[frame]);
}

//상단 점수판과 조작 안내를 그림
void GameView::Panel(const GameSession& game, bool muted) const
{
    Rect(30, 26, 900, 66, 0xe51a232d);
    wchar_t label[80]{}, stats[100]{};
    std::swprintf(label, sizeof label / sizeof * label, L"%02d / %02d    %ls", game.Stage() + 1, StageCount, GameSession::StageName(game.Stage()));
    std::swprintf(stats, sizeof stats / sizeof * stats, L"빛 %03d     점수 %05d", game.Shards(), game.Score());
    Text(m_smallFont, 50, 39, label, Paper);
    Text(m_smallFont, 672, 39, stats, Light);
    Rect(50, 74, 860, 4, 0xff4d5963);
    Rect(50, 74, 860 * game.StageProgress(), 4, Light);
    (void)muted;
    Text(m_smallFont, 30, 493, L"Space : 점프 / 연달아 2번 누르면 2단 점프    아래 방향키 : 미끄러지기    ESC / P 키 : 일시정지    F10 : 그만하기",
        game.Stage() == 3 ? Ink : Muted);
    if (game.Distance() < 1400)
    {
        constexpr std::array<const wchar_t*, 4> hints{
            L"가시  점프    |    연기  아래 방향키 길게",
            L"용암  공중에서 스페이스바를 한 번 더 누르세요",
            L"고철  점프    |    표지판  아래 방향키 길게",
            L"함정  점프    |    구덩이  2단 점프    |    매  아래 방향키 길게" };
        Rect(188, 113, 600, 38, 0xca19222c);
        Text(m_smallFont, 209, 124, hints[game.Stage()], Paper);
    }
}

//엔딩 방을 그림
void GameView::Ending(const GameSession& game) const
{
    Rect(0, 0, ScreenWidth, ScreenHeight, 0xffe8d9c2);
    Rect(0, 420, ScreenWidth, 120, 0xffb9987b);
    Rect(42, 35, 215, 270, 0xffa08070);
    Rect(51, 44, 197, 252, 0xffffe3ac);
    Oval(110, 130, 100, 100, 0xfffff6d0);
    Rect(145, 44, 8, 252, 0xffa08070);
    Rect(51, 185, 197, 8, 0xffa08070);
    for (int i = 0; i < 7; ++i)
    {
        const float x = 302 + (i % 4) * 145.0F;
        const float y = 47 + (i / 4) * 100.0F;
        Rect(x + 4, y + 4, 120, 78, 0x2570472d);
        Rect(x, y, 120, 78, 0xfffaf5df);
        Rect(x + 44, y - 4, 33, 10, 0x99cebd9a);
        if (i < 3)
        {
            Diamond(x + 48, y + 20, 24, 35, 0xffdbbd8d);
            Rect(x + 22, y + 62, 75, 2, 0xffc8bca5);
        }
    }
    Text(m_titleFont, 286, 249, L"완주 성공!", Ink);
    Text(m_bodyFont, 290, 312, L"모든 구간을 끝까지 달렸습니다.", 0xff695a4f);
    Text(m_smallFont, 290, 393, L"엔터  처음으로    |    F10  종료", 0xff695a4f);
    Player(game, 110 + (std::min)(game.SceneTime() * 16, 100.0F), 477, 0.75F);
    wchar_t result[100]{};
    std::swprintf(result, sizeof result / sizeof * result, L"점수 %05d     빛 %03d     최고 기록 %05d",
        game.Score(), game.Shards(), game.BestScore());
    Text(m_smallFont, 460, 488, result, Ink);
}

//장면마다 다른 화면을 골라 그림
void GameView::Draw(const GameSession& game, bool muted) const
{
    m_monochrome = game.State() == Scene::Failed;
    if (game.State() == Scene::Ending)
    {
        Ending(game);
        return;
    }
    Background(game, game.Stage());
    if (game.State() == Scene::Playing || game.State() == Scene::Paused ||
        game.State() == Scene::Failed || game.State() == Scene::Transition)
    {
        Course(game);
        Player(game, PlayerX, game.Feet());
        if (game.Fade() > 0 && game.State() == Scene::Playing)
            Rect(0, 0, ScreenWidth, ScreenHeight, Alpha(game.Fade(), Ink));
        Panel(game, muted);
        if (game.State() == Scene::Playing)
            return;
        if (game.State() == Scene::Transition)
        {
            const float blend = std::clamp(game.SceneTime() / 2.2F, 0.0F, 1.0F);
            Background(game, game.Stage() + 1, blend);
            Rect(0, 0, ScreenWidth, ScreenHeight, Alpha(std::sin(blend * 3.14159265F) * 0.65F, Ink));
            Text(m_smallFont, 244, 212, L"다음 구간으로 이동!", Light);
            Text(m_titleFont, 242, 248, GameSession::StageName(game.Stage() + 1), Paper);
            return;
        }
    }
    else if (game.State() == Scene::Title)
    {
        Rect(0, 0, ScreenWidth, ScreenHeight, 0x55151c24);
        Sprite(m_mailbox, 600, 200, 178, 218, 0xffffffff, &MailboxArt);
        Player(game, 540, 423, 1.35F);
        Text(m_smallFont, 126, 143, L"빛을 모아 완주하세요", Light);
        g2_FontDrawText(m_logoFont, VEC2i{ 120, 181 }, Paper, "%s", "L U M E N");
        Text(m_bodyFont, 125, 257, L"빛을 모아 결승선까지 달려 보세요.", Muted);
        Rect(126, 330, 178, 49, 0xffe4d2a5);
        Text(m_bodyFont, 149, 343, L"엔터  시작", Ink);
        Rect(320, 330, 142, 49, 0xff293641);
        Text(m_bodyFont, 343, 343, L"H  조작법", Paper);
        Text(m_smallFont, 126, 414, L"M  소리    F10  종료", Muted);
        wchar_t best[40]{};
        std::swprintf(best, sizeof best / sizeof * best, L"최고 기록 %05d", game.BestScore());
        Text(m_smallFont, 126, 443, best, Light);
        return;
    }
    else if (game.State() == Scene::Falling)
    {
        Rect(0, 0, ScreenWidth, ScreenHeight, 0xff0d1219);
        for (int i = 0; i < 20; ++i)
        {
            const float y = std::fmod(i * 79.0F + game.SceneTime() * 290, 540.0F);
            Rect(100 + i * 39.0F, y, 1, 25, 0x353b4d5a);
        }
        Oval(348, 175, 260, 170, Alpha((std::min)(game.SceneTime() / 3, 0.7F), 0x005b6d71));
        Text(m_bodyFont, 305, 455, L"빛을 따라 내려가는 중...", Muted);
        return;
    }

    const bool letter = game.State() == Scene::Letter;
    Rect(0, 0, ScreenWidth, ScreenHeight, 0xb00d141c);
    Rect(105, 115, 750, 328, letter ? 0xffe9dfca : 0xf51a232d);
    Rect(105, 115, 4, 328, Light);
    const DWORD fg = letter ? Ink : Paper;
    if (game.State() == Scene::Help)
    {
        Text(m_titleFont, 144, 143, L"플레이 방법", Paper);
        Text(m_bodyFont, 147, 205, L"Space : 점프 / 연달아 2번 누르면 2단 점프", Paper);
        Text(m_bodyFont, 147, 240, L"아래 방향키 : 미끄러지기", Paper);
        Text(m_bodyFont, 147, 275, L"ESC / P 키 : 일시정지", Paper);
        Text(m_bodyFont, 147, 310, L"R : 처음으로", Paper);
        Text(m_bodyFont, 147, 345, L"M : 소리", Paper);
        Text(m_smallFont, 147, 390, L"장애물을 피해 빛의 조각을 모으세요.", Light);
        Text(m_smallFont, 147, 418, L"실패하면 해당 구간부터 다시 시작합니다.", Light);
        Text(m_smallFont, 147, 435, L"엔터  돌아가기", Muted);
        return;
    }
    if (game.State() == Scene::Letter)
    {
        Text(m_smallFont, 148, 147, L"출발 전 안내", 0xff7a6b58);
        Text(m_titleFont, 143, 192, L"같이 달려 봐요!", fg);
        Text(m_bodyFont, 148, 278, L"스페이스바로 점프하고, 공중에서 한 번 더 누르면 2단 점프.", 0xff695d50);
        Text(m_bodyFont, 148, 316, L"아래 방향키를 길게 누르면 미끄러집니다.", 0xff695d50);
        Text(m_smallFont, 148, 393, L"엔터 / 스페이스바  출발", 0xff7a6b58);
        return;
    }
    const bool failed = game.State() == Scene::Failed;
    Text(m_smallFont, 148, 151, failed ? L"기록" : L"숨 고르기", Light);
    Text(m_titleFont, 143, 201, failed ? game.Failure() : L"잠시 쉬어 가요.", Paper);
    wchar_t message[160]{};
    std::swprintf(message, sizeof message / sizeof * message, L"점수 %05d     빛 %03d     최고 기록 %05d",
        game.Score(), game.Shards(), game.BestScore());
    Text(m_bodyFont, 148, 286, message, Muted);
    if (failed)
    {
        Text(m_bodyFont, 148, 335, L"Enter  다시 시작", Light);
        Text(m_bodyFont, 148, 375, L"R  메인 화면", Light);
        Text(m_bodyFont, 148, 415, L"F10  나가기", Light);
    }
    else
    {
        Text(m_bodyFont, 148, 335, L"엔터 / ESC  계속하기", Light);
        Text(m_smallFont, 148, 398, L"R  처음으로    |    F10  종료", Muted);
    }
}
