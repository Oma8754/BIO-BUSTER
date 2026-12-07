#include "Renderer.h"
#include <cctype>
#include <cstring>

namespace bb {

namespace {
// 5x7 bitmap font glyphs (each row is 5 bits, MSB on the left)
struct Glyph {
    char ch;
    uint8_t rows[7];
};

const Glyph FONT_GLYPHS[] = {
    {' ', {0x00,0x00,0x00,0x00,0x00,0x00,0x00}},
    {'!', {0x04,0x04,0x04,0x04,0x04,0x00,0x04}},
    {'"', {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}},
    {'%', {0x19,0x1A,0x04,0x04,0x0B,0x13,0x00}},
    {'\'',{0x04,0x04,0x00,0x00,0x00,0x00,0x00}},
    {'(', {0x02,0x04,0x08,0x08,0x08,0x04,0x02}},
    {')', {0x08,0x04,0x02,0x02,0x02,0x04,0x08}},
    {'+', {0x00,0x04,0x04,0x1F,0x04,0x04,0x00}},
    {',', {0x00,0x00,0x00,0x00,0x04,0x04,0x08}},
    {'-', {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}},
    {'.', {0x00,0x00,0x00,0x00,0x00,0x06,0x06}},
    {'/', {0x01,0x02,0x04,0x04,0x08,0x10,0x00}},
    {'0', {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}},
    {'1', {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}},
    {'2', {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}},
    {'3', {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E}},
    {'4', {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}},
    {'5', {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}},
    {'6', {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}},
    {'7', {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}},
    {'8', {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}},
    {'9', {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}},
    {':', {0x00,0x06,0x06,0x00,0x06,0x06,0x00}},
    {'=', {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}},
    {'?', {0x0E,0x11,0x01,0x02,0x04,0x00,0x04}},
    {'A', {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}},
    {'B', {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}},
    {'C', {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}},
    {'D', {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}},
    {'E', {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}},
    {'F', {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}},
    {'G', {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}},
    {'H', {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}},
    {'I', {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}},
    {'J', {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}},
    {'K', {0x11,0x12,0x14,0x18,0x14,0x12,0x11}},
    {'L', {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}},
    {'M', {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}},
    {'N', {0x11,0x19,0x15,0x13,0x11,0x11,0x11}},
    {'O', {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}},
    {'P', {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}},
    {'Q', {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}},
    {'R', {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}},
    {'S', {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}},
    {'T', {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}},
    {'U', {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}},
    {'V', {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}},
    {'W', {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}},
    {'X', {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}},
    {'Y', {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}},
    {'Z', {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}},
    {'[', {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}},
    {']', {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}},
    {'_', {0x00,0x00,0x00,0x00,0x00,0x00,0x1F}},
};

const uint8_t* findGlyph(char c) {
    char uc = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    for (const auto& g : FONT_GLYPHS) {
        if (g.ch == uc) return g.rows;
    }
    return FONT_GLYPHS[0].rows;
}

inline Color blendColor(Color dst, Color src) {
    uint32_t a = (src >> 24) & 0xFF;
    if (a == 255) return src;
    if (a == 0) return dst;
    uint32_t invA = 255 - a;
    uint32_t sr = (src >> 16) & 0xFF, sg = (src >> 8) & 0xFF, sb = src & 0xFF;
    uint32_t dr = (dst >> 16) & 0xFF, dg = (dst >> 8) & 0xFF, db = dst & 0xFF;
    uint32_t rr = (sr * a + dr * invA) >> 8;
    uint32_t rg = (sg * a + dg * invA) >> 8;
    uint32_t rb = (sb * a + db * invA) >> 8;
    return 0xFF000000u | (rr << 16) | (rg << 8) | rb;
}
} // namespace

Renderer::Renderer() : m_buffer(SCREEN_W * SCREEN_H, Palette::Black) {}

void Renderer::clear(Color c) {
    std::fill(m_buffer.begin(), m_buffer.end(), c);
}

void Renderer::setPixel(int x, int y, Color c) {
    if (x >= 0 && x < SCREEN_W && y >= 0 && y < SCREEN_H) {
        m_buffer[y * SCREEN_W + x] = c;
    }
}

void Renderer::setPixelAlpha(int x, int y, Color c) {
    if (x >= 0 && x < SCREEN_W && y >= 0 && y < SCREEN_H) {
        uint32_t& dst = m_buffer[y * SCREEN_W + x];
        dst = blendColor(dst, c);
    }
}

void Renderer::fillRect(int x, int y, int w, int h, Color c) {
    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(SCREEN_W, x + w);
    int y1 = std::min(SCREEN_H, y + h);
    for (int py = y0; py < y1; ++py) {
        uint32_t* row = &m_buffer[py * SCREEN_W];
        for (int px = x0; px < x1; ++px) {
            row[px] = c;
        }
    }
}

void Renderer::fillRectAlpha(int x, int y, int w, int h, Color c) {
    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(SCREEN_W, x + w);
    int y1 = std::min(SCREEN_H, y + h);
    for (int py = y0; py < y1; ++py) {
        uint32_t* row = &m_buffer[py * SCREEN_W];
        for (int px = x0; px < x1; ++px) {
            row[px] = blendColor(row[px], c);
        }
    }
}

void Renderer::drawRect(int x, int y, int w, int h, Color c) {
    if (w <= 0 || h <= 0) return;
    fillRect(x, y, w, 1, c);
    fillRect(x, y + h - 1, w, 1, c);
    fillRect(x, y, 1, h, c);
    fillRect(x + w - 1, y, 1, h, c);
}

void Renderer::drawLine(int x0, int y0, int x1, int y1, Color c) {
    int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (true) {
        setPixelAlpha(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void Renderer::fillCircle(int cx, int cy, int r, Color c) {
    int r2 = r * r;
    for (int dy = -r; dy <= r; ++dy) {
        for (int dx = -r; dx <= r; ++dx) {
            if (dx * dx + dy * dy <= r2) {
                setPixelAlpha(cx + dx, cy + dy, c);
            }
        }
    }
}

void Renderer::drawSprite(const Sprite& spr, int x, int y, bool flipX, bool flashWhite, Color tint) {
    for (int sy = 0; sy < spr.height; ++sy) {
        int dy = y + sy;
        if (dy < 0 || dy >= SCREEN_H) continue;
        for (int sx = 0; sx < spr.width; ++sx) {
            int dx = x + (flipX ? (spr.width - 1 - sx) : sx);
            if (dx < 0 || dx >= SCREEN_W) continue;
            Color src = spr.pixels[sy * spr.width + sx];
            if ((src >> 24) == 0) continue;
            if (flashWhite) {
                src = Palette::White;
            } else if (tint != 0) {
                src = blendColor(src, tint);
            }
            m_buffer[dy * SCREEN_W + dx] = src;
        }
    }
}

void Renderer::drawSpriteScaled(const Sprite& spr, int x, int y, int scale, bool flipX, bool flashWhite) {
    if (scale <= 1) {
        drawSprite(spr, x, y, flipX, flashWhite);
        return;
    }
    for (int sy = 0; sy < spr.height; ++sy) {
        for (int sx = 0; sx < spr.width; ++sx) {
            int srcX = flipX ? (spr.width - 1 - sx) : sx;
            Color src = spr.pixels[sy * spr.width + srcX];
            if ((src >> 24) == 0) continue;
            if (flashWhite) src = Palette::White;
            fillRect(x + sx * scale, y + sy * scale, scale, scale, src);
        }
    }
}

void Renderer::drawText(int x, int y, const std::string& text, Color c, int scale) {
    int cursorX = x;
    for (char ch : text) {
        if (ch == '\n') {
            cursorX = x;
            y += 9 * scale;
            continue;
        }
        const uint8_t* rows = findGlyph(ch);
        for (int r = 0; r < 7; ++r) {
            uint8_t bits = rows[r];
            for (int col = 0; col < 5; ++col) {
                if (bits & (1 << (4 - col))) {
                    if (scale == 1) {
                        setPixelAlpha(cursorX + col, y + r, c);
                    } else {
                        fillRectAlpha(cursorX + col * scale, y + r * scale, scale, scale, c);
                    }
                }
            }
        }
        cursorX += 6 * scale;
    }
}

int Renderer::measureTextWidth(const std::string& text, int scale) const {
    if (text.empty()) return 0;
    return static_cast<int>(text.size()) * 6 * scale - scale;
}

void Renderer::drawTextCentered(int cx, int y, const std::string& text, Color c, int scale) {
    int w = measureTextWidth(text, scale);
    drawText(cx - w / 2, y, text, c, scale);
}

} // namespace bb
