#pragma once

#include "graphics.hpp"
#include <nds.h>
#include "ui.hpp"

/*
   A 2D array of pixels.
*/
void DemoBackground(int bg, Vec2i dim);

class App
{
    enum AppState : u8
    {
        TempMenu,
        DrawMenu
    };

public:
    App() = default;
    void Init();
    void Run();
    void RunDrawMenu();
    void RunTempMenu();

private:
private:
    AppState app_state = DrawMenu;
    // === app ===
    // ===========

    // === Nintendo DS Graphics ===
    int canvas_background_ = 0;
    // ============================
};

// ==============================
// IMPLEMENTATION
// ==============================

//use powers of 2
// alternates between 1 and 255
inline Bitmap<u8> GetBitmapError(Vec2i dim)
{
    constexpr auto squares = 5;
    Bitmap<u8>     bitmap(dim);
    for (int y = 0; y < dim.y; y++)
    {
        for (int x = 0; x < dim.x; x++)
        {
            bool b                       = !!((x * squares / dim.x + y * squares / dim.x) & 1);
            bitmap.GetPixel(Vec2i(x, y)) = b * 255 + !b;
        }
    }
    return bitmap;
}
inline void DemoBackground(int bg, Vec2i dim)
{
    static u16 palette[256] {};
    for (int i = 1; i < 256; i++)
    {
        palette[i] = RGB5(i * 31 / 256, (i * 31 / 256) >> 3, 31 - i * 31 / 256);
    }
    palette[0] = RGB5(3, 3, 3);
    memcpy(BG_PALETTE, palette, sizeof(palette));

    Bitmap<u8> b(dim);
    for (int y = 0; y < dim.y; y++)
    {
        for (int x = 0; x < dim.x; x++)
        {
            Vec2i p       = Vec2i(x, y);
            b.GetPixel(p) = std::max(1, x);
        }
    }
    memcpy(bgGetGfxPtr(bg), b.GetData(), b.GetBytes());
}

inline void App::Init()
{
    videoSetMode(MODE_5_2D);
    videoSetModeSub(MODE_5_2D);

    lcdMainOnBottom();

    // === Init Background ====
    BG_PALETTE[0]      = RGB5(10, 10, 12);
    canvas_background_ = bgInit(2, BgType_Bmp8, BgSize_B8_256x256, 0, 0);

    DemoBackground(canvas_background_, Vec2i(256, 256)); // #ff0000 TEMP
    // ========================
}
inline void App::RunTempMenu()
{
}
inline void App::RunDrawMenu()
{
    // Temporary for debugging
    consoleDemoInit();

    BitmapCanvas<u8> canvas(Rect(Vec2i(), Vec2i(256, 256)));
    touchPosition    touch_pos = {0};
	Gui::Context gui_context;
    while (true)
    {
        consoleClear();
        scanKeys();
		gui_context.Update();

        // === Touch example ===
        auto keys_held = keysHeld();
        if (keys_held)
        {
            touchRead(&touch_pos);
            Vec2i p(touch_pos.px, touch_pos.py);
            printf("%i, %i", p.x, p.y);

            memcpy(bgGetGfxPtr(canvas_background_), canvas.GetData(), canvas.GetBytes());
        }
        // =====================
        swiWaitForVBlank();
    }
}
inline void App::Run()
{
    while (true)
    {
        switch (app_state)
        {
        case DrawMenu:
        {
            RunDrawMenu();
            break;
        }
        case TempMenu: RunTempMenu(); break;
        }
    }
}
