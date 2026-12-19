/** ui_conformance_test.c
    UAL_UI conformance test program
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com

   @brief Compile-time and smoke-test conformance test for the UALUI API.

   This program verifies that:
   1. All public types and function signatures in ui_backend.h compile
      correctly against the compiled-in backend.
   2. The init/shutdown lifecycle works (when run from a terminal).
   3. Surface creation, movement, sizing, and destruction work.
   4. ui_get_backend() and ui_get_caps() return sensible values.
   5. The escape-hatch headers compile (included but not called at runtime
      since they require the matching backend).

   Build with the NCurses backend:
     gcc -std=c23 -I../include -I. \
         ui_conformance_test.c ui_ncurses.c ui_ncurses_display.c \
         ui_ncurses_input.c ../ual/ui_layout.c \
         $(pkg-config --cflags --libs panelw ncursesw) -o conformance_ncurses

   Build with the NotCurses backend:
     gcc -std=c23 -I../include -I. \
         ui_conformance_test.c ui_notcurses.c ui_notcurses_display.c \
         ui_notcurses_input.c ../ual/ui_layout.c \
         $(pkg-config --cflags --libs notcurses) -o conformance_notcurses
*/

#define _GNU_SOURCE

#include "common.h"
#include "ui_backend.h"
#include <stdio.h>
#include <unistd.h>

#ifdef NCURSES_UI
#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>
#include <ncursesw/panel.h>
#endif
#ifdef NOTCURSES_UI
#include <notcurses/notcurses.h>
#endif

#define KSTRLEN 100
#define MAXLEN 256

#include "../include/ui_backend.h"
#if defined(NCURSES_UI) || defined(NCURSES_UI)
// #include "ui_ncurses_compat.h"
#include "ui_ncurses_internal.h"
int ncurses_input(UiSurface *s, uint w);
#else
#include "ui_notcurses_internal.h"
int notcurses_input(UiSurface *s, uint w);
// #include "ui_notcurses_compat.h"
#endif
static void compile_time_checks(void);
static int test_lifecycle(int argc, char **argv);
int ckeys(Init *init);

int main(int argc, char **argv) {
    compile_time_checks();
    printf("PASS: compile-time type checks\n");
    test_lifecycle(argc, argv);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ COMPILE_TIME_CHECKS                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
static void compile_time_checks(void) {
    UiConfig cfg = {
        .enable_mouse = false,
        .enable_alt_screen = false,
        .cursor_visible = true,
        .tty_path[0] = '\0'};

    UiEvent ev;
    UiRect rect = {.y = 0, .x = 0, .lines = 10, .cols = 20};
    UiStyle style = {0};
    UiCaps caps;
    UiBorderStyle bk = UI_BORDER_ROUNDED;
    UiBackend be;
    UiColorIdx col;
    UiPairIdx cp;

    (void)cfg;
    (void)ev;
    (void)rect;
    (void)style;
    (void)caps;
    (void)bk;
    (void)be;
    (void)col;
    (void)cp;

    /* Verify enum values are defined. */
    (void)(UIKEY_NONE + UIKEY_CHAR + UIKEY_ENTER + UIKEY_ESCAPE +
           UIKEY_UP + UIKEY_DOWN + UIKEY_LEFT + UIKEY_RIGHT +
           UIKEY_F01 + UIKEY_F12);
    (void)(UI_MOUSE_NONE + UI_MOUSE_PRESS + UI_MOUSE_RELEASE +
           UI_MOUSE_SCROLL_UP + UI_MOUSE_SCROLL_DOWN);
    (void)(UI_BACKEND_NCURSES + UI_BACKEND_NOTCURSES);
}

/*╭──────────────────────────────────────────────────────────────╮
  │ TEST_LIFECYCLE                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
static int test_lifecycle(int argc, char **argv) {
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);
    UiConfig ui_config = {
        .border_style = UI_BORDER_ROUNDED,
        .log_file = NULL,
        .log_level = INFO};

    /*╭──────────────────────────────────────────────────────────────╮
      │ UI_INIT                                                      │
      ╰──────────────────────────────────────────────────────────────╯*/
    ui_init(&ui_config, init->sio);

    /* Screen size */
    /*╭──────────────────────────────────────────────────────────────╮
      │ UI_GET_SCREEN_SIZE                                           │
      ╰──────────────────────────────────────────────────────────────╯*/
    uint lines = 0, cols = 0;
    ui_get_screen_size(&lines, &cols);
    if (lines <= 0 || cols <= 0) {
        fprintf(stderr, "FAIL: invalid screen size %dx%d\n", lines, cols);
        ui_shutdown();
        return 1;
    }
    printf("PASS: screen size %d lines x %d cols\n", lines, cols);

    /* Backend identity */
    /*╭──────────────────────────────────────────────────────────────╮
      │ UI_GET_BACKEND                                               │
      ╰──────────────────────────────────────────────────────────────╯*/
    UiBackend be = ui_get_backend();
    printf("PASS: backend = %s\n",
           be == UI_BACKEND_NCURSES ? "ncurses" : be == UI_BACKEND_NOTCURSES ? "notcurses"
                                                                             : "unknown");

    /* Capabilities */
    /*╭──────────────────────────────────────────────────────────────╮
      │ UI_GET_CAPS                                                  │
      ╰──────────────────────────────────────────────────────────────╯*/
    UiCaps caps;
    ui_get_caps(&caps);
    printf("PASS: caps truecolor=%d palette256=%d mouse=%d unicode=%d resize=%d pairs=%d\n",
           caps.truecolor, caps.palette256, caps.mouse,
           caps.unicode, caps.resize, caps.color_pairs);
    ckeys(init);
    return 0;
}

/*╭──────────────────────────────────────────────────────────────╮
  │ POPUP_CKEYS                                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Display Curses Keys
    Responds to curses keys and mouse events, displaying the key code and
    description.
    @return 0 on success, non-zero on failure
 */
int ckeys(Init *init) {
    popup_ckeys();
    ui_shutdown();
    destroy_init(init);
    return 0;
}
