#include <cx16.h>

int main()
{
    if (cx16_k_screen_mode_set(VIDEOMODE_320x240))
        return 1;

    constexpr unsigned char colors[] = {COLOR_BLUE, COLOR_LIGHTBLUE, COLOR_CYAN, COLOR_WHITE};
    for (;;) {
        for (auto color : colors) {
            cx16_k_graph_set_colors(color, COLOR_BLACK, COLOR_BLACK);
            // Move the endpoints along adjacent edges to trace four curves.
            for (unsigned offset = 0; offset < 240; offset += 3) {
                cx16_k_graph_draw_line(40 + offset, 0, 279, offset);
                cx16_k_graph_draw_line(279, offset, 279 - offset, 239);
                cx16_k_graph_draw_line(279 - offset, 239, 40, 239 - offset);
                cx16_k_graph_draw_line(40, 239 - offset, 40 + offset, 0);
                waitvsync();
            }
        }
    }
}
