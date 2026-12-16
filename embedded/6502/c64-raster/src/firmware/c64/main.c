#include <c64.h>
#include <cbm.h>

static void wait_line(unsigned char line)
{
    while (VIC.rasterline != line) {}
}

int main(void)
{
    static const unsigned char colors[] = {
        COLOR_BLUE, COLOR_LIGHTBLUE, COLOR_CYAN, COLOR_WHITE,
        COLOR_CYAN, COLOR_LIGHTBLUE, COLOR_BLUE, COLOR_BLACK
    };
    cbm_k_chrout(147); // Clear the text screen.
    unsigned char top = 60;
    int direction = 1;

    for (;;) {
        // Synchronize below the visible text area on both PAL and NTSC.
        wait_line(250);
        for (unsigned char i = 0; i < sizeof colors; ++i) {
            wait_line(top + 4 * i);
            VIC.bordercolor = colors[i];
            VIC.bgcolor0 = colors[i];
        }
        top += direction;
        if (top == 60 || top == 200)
            direction = -direction;
    }
}
