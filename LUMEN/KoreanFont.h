#pragma once

#include "glc2d.h"
#include <array>
#include <cstdio>

class KoreanFont
{
public:
    explicit KoreanFont(int pixels)
    {
        m_size = pixels;
        m_textures.fill(-1);
    }

    //글자 아틀라스 페이지들을 불러오고, 하나라도 실패하면 false를 반환
    bool Load()
    {
        for (int page = 0; page < PageCount(); ++page)
        {
            char path[64]{};
            std::snprintf(path, sizeof path, "resource/font/malgun-%d-%d.png", m_size, page);
            m_textures[page] = g2_TextureLoad(path, 0);
            if (m_textures[page] < 0)
            {
                Unload();
                return false;
            }
        }
        return true;
    }

    void Unload()
    {
        for (int& texture : m_textures)
        {
            if (texture >= 0)
                g2_TextureRelease(texture);
            texture = -1;
        }
    }

    //아틀라스의 글자 칸을 하나씩 그려 문장을 출력
    void Draw(long x, long y, const wchar_t* text, DWORD color) const
    {
        const int cell = m_size + 8;
        const int columns = AtlasSize / cell;
        const int perPage = columns * columns;
        float pen = static_cast<float>(x);
        float line = static_cast<float>(y);

        for (; *text; ++text)
        {
            const wchar_t ch = *text;
            if (ch == L'\n')
            {
                pen = static_cast<float>(x);
                line += m_size + 4;
                continue;
            }
            if (ch == L'\r')
                continue;
            if (ch == L' ')
            {
                pen += m_size * 0.36F;
                continue;
            }

            int index = L'?' - FirstAscii;
            float advance = m_size * 0.65F;
            if (ch >= FirstAscii && ch <= LastAscii)
                index = ch - FirstAscii;
            else if (ch >= FirstHangul && ch <= LastHangul)
            {
                index = AsciiCount + ch - FirstHangul;
                advance = static_cast<float>(m_size);
            }
            else if (ch >= FirstJamo && ch <= LastJamo)
            {
                index = AsciiCount + HangulCount + ch - FirstJamo;
                advance = static_cast<float>(m_size);
            }
            else if (ch >= 0xd800 && ch <= 0xdbff && text[1] >= 0xdc00 && text[1] <= 0xdfff)
                ++text;

            const int slot = index % perPage;
            const long left = (slot % columns) * cell;
            const long top = (slot / columns) * cell;
            const RECT source{ left, top, left + cell, top + cell };
            const VEC2 position{ pen + (advance - cell) * 0.5F, line - 4.0F };
            g2_Draw2D(m_textures[index / perPage], &source, &position, nullptr, nullptr, 0, color);
            pen += advance;
        }
    }

private:
    static constexpr int AtlasSize = 2048;
    static constexpr wchar_t FirstAscii = 0x20, LastAscii = 0x7e;
    static constexpr wchar_t FirstHangul = 0xac00, LastHangul = 0xd7a3;
    static constexpr wchar_t FirstJamo = 0x3131, LastJamo = 0x318e;
    static constexpr int AsciiCount = LastAscii - FirstAscii + 1;
    static constexpr int HangulCount = LastHangul - FirstHangul + 1;
    static constexpr int GlyphCount = AsciiCount + HangulCount + LastJamo - FirstJamo + 1;
    static constexpr int MinColumns = AtlasSize / (44 + 8);
    static constexpr int MaxPages = (GlyphCount + MinColumns * MinColumns - 1) / (MinColumns * MinColumns);

    int PageCount() const
    {
        const int columns = AtlasSize / (m_size + 8);
        const int perPage = columns * columns;
        return (GlyphCount + perPage - 1) / perPage;
    }

    int m_size;
    std::array<int, MaxPages> m_textures;
};
