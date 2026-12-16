#include <atari.h>

int main(void)
{
    // The OS maintains a pointer to the 40 by 24 text display.
    volatile unsigned char *screen = OS.savmsc;
    unsigned char x = 20, y = 12;
    int dx = 1, dy = 0;
    for (;;) {
        unsigned char start = OS.rtclok[2];
        while ((unsigned char)(OS.rtclok[2] - start) < 4) {}

        // The joystick direction bits and trigger are active low.
        unsigned char stick = ~OS.stick0 & 0x0f;
        if (stick) {
            dx = ((stick & JOY_RIGHT_MASK) != 0) - ((stick & JOY_LEFT_MASK) != 0);
            dy = ((stick & JOY_DOWN_MASK) != 0) - ((stick & JOY_UP_MASK) != 0);
        }
        x += dx;
        y += dy;
        if (x >= 40)
            x = dx < 0 ? 39 : 0;
        if (y >= 24)
            y = dy < 0 ? 23 : 0;
        screen[40 * y + x] = OS.strig0 ? 0x80 : 0; // Inverse space or space.
    }
}
