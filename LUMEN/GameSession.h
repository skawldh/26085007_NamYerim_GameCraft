#pragma once
#include <string>
#include <vector>

constexpr int ScreenWidth = 960;
constexpr int ScreenHeight = 540;
constexpr float GroundY = 426.0F;
constexpr float PlayerX = 236.0F;
constexpr int StageCount = 4;

enum class Scene { Title, Help, Letter, Falling, Playing, Paused, Transition, Failed, Ending };
enum class HazardKind { Ground, Ceiling, Flying, Pit };
enum class Sound { Jump, DoubleJump, Slide, Collect0, Collect1, Collect2, Collect3, Hit, Transition, Finish };

struct GameInput
{
    bool confirm = false;
    bool jump = false;
    bool slide = false;
    bool pause = false;
    bool menu = false;
    bool help = false;
};
struct Hazard { HazardKind kind; float x, width; };
struct Shard { float x, y; bool collected = false; };
struct Spark { float x, y, vx, vy, life; };

class GameSession
{
public:
    void Update(float dt, const GameInput& input);
    void ReturnToTitle();
    Scene State() const
    {
        return m_state;
    }
    int Stage() const
    {
        return m_stage;
    }
    float Distance() const
    {
        return m_distance;
    }
    float StageLength() const;
    float StageProgress() const;
    float Speed() const;
    float Elapsed() const
    {
        return m_elapsed;
    }
    float SceneTime() const
    {
        return m_sceneTime;
    }
    float Fade() const
    {
        return m_fade;
    }
    float Feet() const
    {
        return m_feet;
    }
    float PlayerWidth() const;
    float PlayerHeight() const;
    float Stretch() const
    {
        return m_stretch;
    }
    bool Grounded() const
    {
        return m_jumps == 0;
    }
    bool Sliding() const
    {
        return m_sliding;
    }
    int JumpCount() const
    {
        return m_jumps;
    }
    int Shards() const
    {
        return m_totalShards;
    }
    int StageShards() const
    {
        return m_stageShards;
    }
    int Score() const;
    int BestScore() const
    {
        return m_bestScore;
    }
    void SetBestScore(int value)
    {
        m_bestScore = value;
    }
    const wchar_t* Failure() const
    {
        return m_failure;
    }
    const std::vector<Hazard>& Hazards() const
    {
        return m_hazards;
    }
    const std::vector<Shard>& ShardsInStage() const
    {
        return m_shards;
    }
    const std::vector<Spark>& Sparks() const
    {
        return m_sparks;
    }
    const std::vector<Sound>& Sounds() const
    {
        return m_sounds;
    }
    float ScreenX(float worldX) const
    {
        return PlayerX + worldX - m_distance;
    }
    static const wchar_t* StageName(int index);

private:
    void Enter(Scene next);
    void StartStage(int index);
    void Collect(Shard& shard);
    void CheckHazards();
    void PlayStep(float dt, const GameInput& input);
    Scene m_state = Scene::Title;
    int m_stage = 0, m_totalShards = 0, m_stageShards = 0, m_checkpointShards = 0, m_bestScore = 0;
    float m_elapsed = 0, m_sceneTime = 0, m_distance = 0, m_feet = GroundY, m_velocity = 0, m_stretch = 0, m_fade = 0;
    int m_jumps = 0;
    bool m_sliding = false;
    const wchar_t* m_failure = L"";
    std::vector<Hazard> m_hazards;
    std::vector<Shard> m_shards;
    std::vector<Spark> m_sparks;
    std::vector<Sound> m_sounds;
};
