#pragma once
#include "Types.h"
#include <vector>
#include <string>

namespace bb {

struct Sprite {
    int width = 0;
    int height = 0;
    std::vector<Color> pixels; // Row-major 0xAARRGGBB; alpha==0 is transparent
};

class Renderer {
public:
    Renderer();

    void clear(Color c);
    void setPixel(int x, int y, Color c);
    void setPixelAlpha(int x, int y, Color c);

    void fillRect(int x, int y, int w, int h, Color c);
    void fillRectAlpha(int x, int y, int w, int h, Color c);
    void drawRect(int x, int y, int w, int h, Color c);
    void drawLine(int x0, int y0, int x1, int y1, Color c);
    void fillCircle(int cx, int cy, int r, Color c);

    void drawSprite(const Sprite& spr, int x, int y, bool flipX = false, bool flashWhite = false, Color tint = 0);
    void drawSpriteScaled(const Sprite& spr, int x, int y, int scale, bool flipX = false, bool flashWhite = false);

    // Built-in crisp 5x7 bitmap pixel font
    void drawText(int x, int y, const std::string& text, Color c, int scale = 1);
    void drawTextCentered(int cx, int y, const std::string& text, Color c, int scale = 1);
    int measureTextWidth(const std::string& text, int scale = 1) const;

    const uint32_t* data() const { return m_buffer.data(); }
    int width() const { return SCREEN_W; }
    int height() const { return SCREEN_H; }

private:
    std::vector<uint32_t> m_buffer;
};

} // namespace bb
