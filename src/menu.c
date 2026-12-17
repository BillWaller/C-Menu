/*  menu.c
    Command line start-up for C-Menu components
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */
#define _GNU_SOURCE
#include "common.h"
#include <string.h>

// #ifdef NCURSES_UI
// #define NCURSES_WIDECHAR 1
// #include <ncursesw/ncurses.h>
// #include <ncursesw/panel.h>
// #endif
// #ifdef NOTCURSES_UI
// #include <notcurses/notcurses.h>
// #endif

#include <fcntl.h>
/** @brief This function is responsible for cleaning up the terminal state and
   exiting the program.
    @details This function is typically registered to be called when the program
   exits, ensuring that the terminal is properly restored to its original state,
   even if the program encounters an error or is terminated unexpectedly. The
   end_pgm function performs the following actions:
    1. It calls win_del() to delete any windows that may have been created
   during the program's execution.
    2. It calls destroy_curses() to clean up the ncurses library and restore the
   terminal to its normal state.
    3. It calls restore_shell_tioctl() to restore the terminal's input/output
   settings to their original state.
    4. Finally, it calls exit(EXIT_FAILURE) to terminate the program with a
   failure status, indicating that the program has encountered an error or is
   exiting due to an unexpected condition. By defining this function and
   registering it to be called on program exit, you can help ensure that the
   terminal is properly cleaned up and restored, preventing any issues with the
   terminal state after the program has exited. */
static void end_pgm(void) {
    exit(EXIT_SUCCESS);
}

int main(int argc, char **argv) {
    int rc;
    char pgm_name[MAXLEN];
    capture_shell_tioctl();
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);
    UiConfig ui_config = {
        .border_style = UI_BORDER_ROUNDED,
        .log_file = NULL,
        .log_level = INFO};
    ui_init(&ui_config, init->sio);
    rc = atexit(end_pgm);
    if (rc != 0) {
        fprintf(stderr, "\n");
        fprintf(stderr, _("Cannot set exit function"));
        fprintf(stderr, "\n");
        exit(EXIT_FAILURE);
    }
    sig_prog_mode();
    capture_program_tioctl();
    base_name(pgm_name, argv[0]);
    if (!strcmp(pgm_name, "menu")) {
        new_menu(init, init->argc, init->argv, LINES / 14, COLS / 14);
        menu_engine(init);
    } else if (!strcmp(pgm_name, "form")) {
        init_form(init, init->argc, init->argv, LINES / 14, COLS / 14);
    } else if (!strcmp(pgm_name, "pick")) {
        init_pick(init, init->argc, init->argv, 0, 0);
    } else if (!strcmp(pgm_name, "view")) {
        View *view = new_view(init);
        if (init->lines > 0 || init->cols > 0) {
            if (init->h_shift == 0)
                init->h_shift = view->cols / 3;
            if (!init_view_boxwin(init)) {
                view_file(init);
            }
        } else if (!init_view_full_screen(init)) {
            view_file(init);
        }
    } else if (!strcmp(pgm_name, "ckeys"))
        popup_ckeys();
    destroy_view(init);
    ui_shutdown();
    destroy_init(init);
    exit(EXIT_SUCCESS);
}

/*╭──────────────────────────────────────────────────────────────╮
  │ CMENU_SHUTDOWN                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
void cmenu_shutdown(Init *init) {
    destroy_view(init);
    ui_shutdown();
    destroy_init(init);
}

/*╭──────────────────────────────────────────────────────────────╮
  │ CMENU_ABEND                                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
void cmenu_abend(Init *init, int ec, char *s) {
    cmenu_shutdown(init);
    restore_shell_tioctl();
    sig_dfl_mode();
    fprintf(stderr, _("\n\nABEND: %s (code: %d)\n"), s, ec);
    exit(EXIT_FAILURE);
}
