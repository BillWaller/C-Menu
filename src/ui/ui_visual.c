/*  ui_visual.c
    Small program to test UI Notcurses image display
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */
#define _GNU_SOURCE
#define _XOPEN_SOURCE 600
#include <common.h>

int main(int argc, char **argv) {
    UiMultiMedia mm;
    char image_file[256] = _("photos/mountainside_flowers.jpg");
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);
    UiConfig ui_config = {.border_style = UI_BORDER_HEAVY};
    ui_init(&ui_config, init->sio);
    if (ui_display_image(&mm, image_file, -1, -1, 30, 0)) {
        UiEvent ev;
        ui_get_event(mm.sfc, WIN, NULL, &ev, -1);
        ui_visual_destroy(&mm);
    }
    ui_render();
    ui_shutdown();
    exit(EXIT_SUCCESS);
}
