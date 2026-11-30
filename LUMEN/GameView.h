#pragma once
#include <array>
#include "KoreanFont.h"

class GameSession;

class GameView
{
public:
    bool Load();
    void Unload();
    void Draw(const GameSession& game, bool muted) const;

private:
    void Rect(float x, float y, float w, float h, unsigned long color) const;
    void Oval(float x, float y, float w, float h, unsigned long color) const;
    void Diamond(float x, float y, float w, float h, unsigned long color) const;
    void Sprite(int texture, float x, float y, float w, float h, unsigned long color = 0xffffffff,
        const RECT* source = nullptr) const;
    void Text(const KoreanFont& font, long x, long y, const wchar_t* text, unsigned long color) const;
    void Background(const GameSession& game, int stage, float opacity = 1) const;
    void Course(const GameSession& game) const;
    void Player(const GameSession& game, float x, float feet, float size = 1) const;
    void Panel(const GameSession& game, bool muted) const;
    void Ending(const GameSession& game) const;
    std::array<int, 4> m_skies{ -1, -1, -1, -1 };
    std::array<int, 4> m_scenery{ -1, -1, -1, -1 };
    std::array<int, 8> m_objects{ -1, -1, -1, -1, -1, -1, -1, -1 };
    mutable bool m_monochrome = false;
    int m_shapes = -1, m_player = -1, m_mailbox = -1, m_tree = -1;
    KoreanFont m_smallFont{ 16 }, m_bodyFont{ 21 }, m_titleFont{ 44 };
    int m_logoFont = -1;
};
