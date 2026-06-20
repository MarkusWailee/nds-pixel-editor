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
    uint8_t     image[256 * 256] { };
    // init colors
    for (int i = 0; i < 256; i++)
    {
        uint8_t c  = i * 31 >> 8;
        palette[i] = RGB5(c, c, c);
    }
    memcpy(BG_PALETTE, palette, sizeof(palette));
    for (int x = 0; x < 256; x++)
    {
        for (int y = 0; y < 256; y++)
        {
            image[x + y * 256] = (x + y * 256) % 256;
        }
    }

    videoSetMode(MODE_5_2D);
	vramSetBankA(VRAM_A_LCD);
    memcpy(VRAM_A, image, sizeof(image));
	vramSetBankA(VRAM_A_MAIN_BG);
    int bg1 = bgInit(
        3, // background layer
        BgType_Bmp8, // 16-bit bitmap
        BgSize_B8_256x256, // size
        0, // map base
        0 // tile base (unused)
    );
    int bg2 = bgInit(
        3, // background layer
        BgType_Bmp8, // 16-bit bitmap
        BgSize_B8_256x256, // size
        0, // map base
        0 // tile base (unused)
    );

    while (1)
    {
		bgShow(bg1);
        swiWaitForVBlank();
    }
}
