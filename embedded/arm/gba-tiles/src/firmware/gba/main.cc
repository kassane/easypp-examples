#include <libgba/gba.h>
#include "spritesheet_wave.inc"

int main()
{
    // Use tile zero everywhere. Screen block 1 holds the 32 by 32 tile map.
    *REG_DISPCNT = 1 << 7; // Forced blank while writing video memory.
    for (unsigned i = 0; i < PALETTE_SIZE; ++i)
        BG_PALETTE[i] = PALETTE[i];
    for (unsigned i = 0; i < TILESET_SIZE; ++i)
        VRAM_PTR[i] = TILESET[i];
    for (unsigned i = 0; i < 32 * 32; ++i)
        VRAM_PTR[1024 + i] = 0;

    *REG_BG0CNT = 1 << 8;
    *REG_DISPCNT = MODE_0 | BG0_ENABLE;
    unsigned scroll = 0;
    for (;;) {
        while (*REG_VCOUNT >= 160) {}
        while (*REG_VCOUNT < 160) {}
        *REG_BG0HOFS = scroll++;
    }
}
