#include <nds.h>
#include <stdio.h>

namespace gfx
{

    // Layout Binary: 0bbbbbgggggrrrrr
    struct Bgr555
    {
        Bgr555() = default;
        Bgr555(uint16_t c)
            : data(c)
        {
        }
        Bgr555& operator=(uint16_t d)
        {
            data = d;
            return *this;
        }
        static Bgr555 Rgb555(uint8_t r, uint8_t g, uint8_t b)
        {
            Bgr555 d;
            d.data = RGB5(r, g, b);
            return d;
        }
        static Bgr555 Rgb888(uint8_t r, uint8_t g, uint8_t b)
        {
            Bgr555 d;
            d.data = RGB8(r, g, b);
            return d;
        }

    private:
        uint16_t data = 0;
    };
} // namespace gfx

int main(int argc, char* argv[])
{
    gfx::Bgr555 palette[256] { };
    uint8_t     image1[256 * 256] { };
    uint8_t     image2[256 * 256] { };
    for (int i = 0; i < 256; i++)
    {
        uint8_t c  = i * 31 >> 8;
        palette[i] = RGB5(c, c, c);
    }
	palette[0] = RGB5(0,0,0);
	for(int x = 0; x < 256; x++)
		for(int y = 0; y < 256; y++)
		{
			int u = x - 128;
			int v = y - 128;
			image1[x+y*256] = sqrt32(u*u+v*v)&0xff;
		}
	for(int x = 0; x < 256; x++)
		for(int y = 0; y < 256; y++)
		{
			int u = x - 128;
			int v = y - 128;
			image2[x+y*256] = ((x+y)>>2)&1? 0: 255;
		}

	videoSetMode(MODE_5_2D);
	vramSetBankA(VRAM_A_MAIN_BG);
	// vramSetBankB(VRAM_B_MAIN_BG);
	memcpy(BG_PALETTE, palette, sizeof(palette));


	int bg1 = bgInitHidden(2, BgType_Bmp8, BgSize_B8_256x256, 0, 0);
	bgSetScale(bg1, 1<<9, 1<<9);
	bgSetScroll(bg1, -256, 0);
	bgUpdate();
	memcpy(bgGetGfxPtr(bg1), image1, sizeof(image1));


	int bg2 = bgInitHidden(3, BgType_Bmp8, BgSize_B8_256x256, 4, 0);
	bgSetScale(bg2, 1<<9, 1<<9);
	bgSetScroll(bg2, 0, 0);
	bgUpdate();
	memcpy(bgGetGfxPtr(bg2), image2, sizeof(image2));

	// bgSetPriority(bg1, 0);
	// bgSetPriority(bg2, 1);
	bgUpdate();

	bgShow(bg1);
	bgShow(bg2);

    while (1)
    {
        swiWaitForVBlank();
    }
}
