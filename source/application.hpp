#pragma once

#include "graphics.hpp"
#include "math/rect.hpp"
#include <nds.h>
#include <stdint.h>
#include <string>
#include <vector>

/*
   A 2D array of pixels.
*/
void DemoBackground(int bg, Vec2i dim)
{
	static u16 palette[256] {};
	auto       clamp = [](int index)
	{
		index = std::max(0, std::min(31, index));
		return index;
	};
	for (int i = 1; i < 256; i++)
	{
		palette[i] = RGB5(i * 31 / 256, 0, 31 - i * 31 / 256);
	}
	palette[0] = RGB5(31, 31, 31);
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

struct Canvas
{
	Bitmap<u8> canvas;

	template <typename Func>
	void Draw(Func&& callback) { callback(); }

	void LineTool(Vec2i p1, Vec2i p2)
	{
		// Can we change this
		Draw([&]
		    {
			    if (true)
				    for (int i = 0; i < 100; i++)
				    {
				    }
		    });
		// To this?
	}
};

class App
{
public:
	App() = default;
	void Init()
	{
		videoSetMode(MODE_5_2D);
		videoSetModeSub(MODE_5_2D);

		canvas = Bitmap<u8>(Vec2i(256, 256));

		// Temporary for debugging
		// consoleDemoInit();
		lcdMainOnBottom();

		// === Init Background ====
		BG_PALETTE[0]      = RGB5(10, 10, 12);
		canvas_background_ = bgInit(2, BgType_Bmp8, BgSize_B8_256x256, 0, 0);

		DemoBackground(canvas_background_, Vec2i(256, 256)); // #ff0000 TEMP
		// ========================
	}
	void HandleDrawing() { }
	void Run()
	{
		touchPosition touch_pos = {0};
		while (true)
		{
			consoleClear();
			scanKeys();

			// === Touch example ===
			auto keys_held = keysHeld();
			if (keys_held)
			{
				touchRead(&touch_pos);
				Vec2i p(touch_pos.px, touch_pos.py);
				// printf("(%i, %i)\n", p.x, p.y);
				canvas.GetPixel(p) = 1;

				UpdateBackground();
			}
			// =====================

			swiWaitForVBlank();
		}
	}
private:
	void UpdateBackground()
	{
		memcpy(bgGetGfxPtr(canvas_background_), canvas.GetData(), canvas.GetBytes());
	}
private:
	// === app ===
	Bitmap<u8> canvas;
	// ===========

	// === Nintendo DS Graphics ===
	int canvas_background_ = 0;
	// ============================
};
