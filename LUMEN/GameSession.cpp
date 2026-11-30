#include "GameSession.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace
{
    constexpr std::array<float, StageCount> Speeds{ 225, 285, 345, 405 };
    constexpr float StageSeconds = 48;
}

//구간별 이름을 반환
const wchar_t* GameSession::StageName(int index)
{
    constexpr std::array<const wchar_t*, StageCount> names{
        L"1구간 | 늪지 동굴", L"2구간 | 용암 동굴", L"3구간 | 빌딩 숲", L"4구간 | 초원의 길" };
    return names[index];
}

float GameSession::StageLength() const
{
    return (Speeds[m_stage] + 15) * StageSeconds;
}

float GameSession::StageProgress() const
{
    return std::clamp(m_distance / StageLength(), 0.0F, 1.0F);
}

float GameSession::Speed() const
{
    return Speeds[m_stage] + 30 * StageProgress();
}

float GameSession::PlayerWidth() const
{
    return m_sliding ? (m_stage == 3 ? 78.0F : 54.0F) : (m_stage == 3 ? 70.0F : 42.0F);
}

float GameSession::PlayerHeight() const
{
    return m_sliding ? 25.0F : (m_stage == 3 ? 82.0F : 51.0F);
}

//달성 거리 점수와 빛 점수를 합산
int GameSession::Score() const
{
    float previous = 0;
    for (int index = 0; index < m_stage; ++index)
        previous += (Speeds[index] + 15) * StageSeconds;
    return static_cast<int>((previous + m_distance) / 10) + m_totalShards * 50;
}

void GameSession::Enter(Scene next)
{
    m_state = next;
    m_sceneTime = 0;
}

void GameSession::ReturnToTitle()
{
    Enter(Scene::Title);
    m_stage = 0;
    m_checkpointShards = m_totalShards = m_stageShards = 0;
    m_distance = 0;
    m_feet = GroundY;
    m_jumps = 0;
    m_sliding = false;
    m_hazards.clear();
    m_shards.clear();
    m_sparks.clear();
    m_sounds.clear();
}

void GameSession::StartStage(int index)
{
    m_stage = index;
    Enter(Scene::Playing);
    m_stageShards = 0;
    m_totalShards = m_checkpointShards;
    m_distance = 0;
    m_feet = GroundY;
    m_velocity = m_stretch = 0;
    m_fade = 1;
    m_jumps = 0;
    m_sliding = false;
    m_failure = L"";
    m_hazards.clear();
    m_shards.clear();
    m_sparks.clear();

    //9개 구획마다 장애물과 빛을 배치
    const float spacing = (StageLength() - 1700) / 9;
    for (int section = 0; section < 9; ++section)
    {
        const float start = 850 + section * spacing;
        m_hazards.push_back({ HazardKind::Ground, start, m_stage == 2 ? 65.0F : 56.0F });
        if (m_stage == 0)
            m_hazards.push_back({ HazardKind::Ceiling, start + spacing * 0.51F, 124 });
        else if (m_stage == 1)
            m_hazards.push_back({ HazardKind::Pit, start + spacing * 0.51F, 280 });
        else if (m_stage == 2)
            m_hazards.push_back({ HazardKind::Flying, start + spacing * 0.51F, 120 });
        else
            m_hazards.push_back({ section % 2 == 0 ? HazardKind::Pit : HazardKind::Flying,
                start + spacing * 0.51F, section % 2 == 0 ? 345.0F : 124.0F });

        m_shards.push_back({ start - 165, GroundY - 25 });
        m_shards.push_back({ start + 20, GroundY - 108 });
        const float second = start + spacing * 0.51F;
        const bool low = m_stage == 0 || m_stage == 2 || (m_stage == 3 && section % 2 != 0);
        m_shards.push_back({ second + 35, GroundY - (low ? 16 : 132) });
        m_shards.push_back({ start + spacing * 0.85F, GroundY - 25 });
    }
}

//장면 상태에 따라 입력을 분기 처리
void GameSession::Update(float dt, const GameInput& input)
{
    m_sounds.clear();
    if (!std::isfinite(dt) || dt <= 0)
        return;
    dt = std::min(dt, 0.05F);
    m_elapsed += dt;
    m_sceneTime += dt;
    if (input.menu && m_state != Scene::Title)
    {
        ReturnToTitle();
        return;
    }
    if (input.pause && (m_state == Scene::Playing || m_state == Scene::Paused))
    {
        Enter(m_state == Scene::Playing ? Scene::Paused : Scene::Playing);
        return;
    }
    switch (m_state)
    {
    case Scene::Title:
        if (input.help)
            Enter(Scene::Help);
        else if (input.confirm)
            Enter(Scene::Letter);
        return;
    case Scene::Help:
        if (input.confirm || input.help)
            Enter(Scene::Title);
        return;
    case Scene::Letter:
        if (input.confirm || input.jump)
        {
            Enter(Scene::Falling);
            m_sounds.push_back(Sound::Transition);
        }
        return;
    case Scene::Falling:
        if (m_sceneTime > 2.3F || input.confirm || input.jump)
        {
            m_checkpointShards = 0;
            StartStage(0);
        }
        return;
    case Scene::Transition:
        if (m_sceneTime >= 2.2F)
        {
            m_checkpointShards = m_totalShards;
            StartStage(m_stage + 1);
            m_sounds.push_back(Sound::Transition);
        }
        return;
    case Scene::Failed:
        if (input.confirm && m_sceneTime > 0.35F)
            StartStage(m_stage);
        return;
    case Scene::Paused:
        if (input.confirm)
            Enter(Scene::Playing);
        return;
    case Scene::Ending:
        if (input.confirm && m_sceneTime > 1)
            ReturnToTitle();
        return;
    case Scene::Playing:
        PlayStep(dt, input);
        return;
    }
}

//실제 플레이 구간의 물리와 판정을 진행
void GameSession::PlayStep(float dt, const GameInput& input)
{
    m_fade = std::max(0.0F, m_fade - dt * 0.8F);
    m_distance = std::min(StageLength(), m_distance + Speed() * dt);
    const bool wasSliding = m_sliding;
    m_sliding = input.slide && m_jumps == 0;
    if (m_sliding && !wasSliding)
        m_sounds.push_back(Sound::Slide);
    m_stretch *= std::exp(-13 * dt);
    if (input.jump && !m_sliding && m_jumps < 2)
    {
        ++m_jumps;
        m_velocity = m_stage == 3 ? -470.0F : -420.0F;
        m_stretch = 0.21F;
        m_sounds.push_back(m_jumps == 1 ? Sound::Jump : Sound::DoubleJump);
    }
    if (m_jumps > 0)
    {
        m_velocity += 1160 * dt;
        m_feet += m_velocity * dt;
        if (m_feet >= GroundY)
        {
            m_feet = GroundY;
            m_velocity = 0;
            m_jumps = 0;
            m_stretch = -0.24F;
        }
    }
    CheckHazards();
    if (m_state == Scene::Failed)
    {
        m_sounds.push_back(Sound::Hit);
        m_bestScore = std::max(m_bestScore, Score());
        return;
    }
    for (Shard& shard : m_shards)
        if (!shard.collected && std::abs(shard.x - m_distance) < PlayerWidth() * 0.5F + 13 &&
            shard.y > m_feet - PlayerHeight() - 12 && shard.y < m_feet + 12)
            Collect(shard);
    for (Spark& spark : m_sparks)
    {
        spark.x += spark.vx * dt;
        spark.y += spark.vy * dt;
        spark.life -= dt;
    }
    m_sparks.erase(std::remove_if(m_sparks.begin(), m_sparks.end(),
        [](const Spark& spark) { return spark.life <= 0; }), m_sparks.end());
    if (m_distance >= StageLength())
    {
        m_bestScore = std::max(m_bestScore, Score());
        if (m_stage < StageCount - 1)
            Enter(Scene::Transition);
        else
        {
            Enter(Scene::Ending);
            m_sounds.push_back(Sound::Finish);
        }
    }
}

//장애물과 플레이어의 충돌을 검사해 실패 문구를 정함
void GameSession::CheckHazards()
{
    const float halfWidth = PlayerWidth() * 0.35F;
    const float top = m_feet - PlayerHeight() * 0.85F;
    const float bottom = m_feet - PlayerHeight() * 0.15F;
    for (const Hazard& hazard : m_hazards)
    {
        if (hazard.kind == HazardKind::Pit)
        {
            if (m_distance <= hazard.x || m_distance >= hazard.x + hazard.width || m_feet < GroundY)
                continue;
            m_failure = L"포기하지마";
        }
        else
        {
            if (m_distance + halfWidth <= hazard.x || m_distance - halfWidth >= hazard.x + hazard.width)
                continue;
            if (hazard.kind == HazardKind::Ground && bottom > GroundY - 36)
                m_failure = L"포기하지마";
            else if ((hazard.kind == HazardKind::Ceiling || hazard.kind == HazardKind::Flying) &&
                top < GroundY - 31 && bottom > GroundY - 126)
                m_failure = L"포기하지마";
            else
                continue;
        }
        Enter(Scene::Failed);
        return;
    }
}

//빛을 모았을 때 점수와 파티클을 처리
void GameSession::Collect(Shard& shard)
{
    shard.collected = true;
    ++m_totalShards;
    ++m_stageShards;
    m_sounds.push_back(static_cast<Sound>(static_cast<int>(Sound::Collect0) + std::min(m_stageShards / 9, 3)));
    for (int index = 0; index < 9; ++index)
    {
        const float angle = index * 0.698132F;
        m_sparks.push_back({ shard.x, shard.y, std::cos(angle) * 96, std::sin(angle) * 96, 0.5F });
    }
}
