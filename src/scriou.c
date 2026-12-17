/*  scriou.c
    Screen IO Support for MENU
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */

/** Terminal Handling
    @defgroup screen_io Screen IO Support
    @brief Provides Terminal Settings for C-MENU Applications and Restores
    Terminal State on Exit
 */

#include "cm.h"
#include <stdbool.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

struct termios shell_tioctl;
struct termios program_tioctl;
bool f_have_shell_tioctl = false;
bool f_have_program_tioctl = false;
bool capture_shell_tioctl();
bool restore_shell_tioctl();
bool capture_program_tioctl();
bool restore_program_tioctl();
bool set_sane_tioctl(struct termios *);
bool mk_raw_tioctl(struct termios *);
char di_getch();

struct termios shell_tioctl, program_tioctl;
struct termios shell_in_tioctl, program_in_tioctl;
struct termios shell_out_tioctl, program_out_tioctl;
struct termios shell_err_tioctl, program_err_tioctl;

/*╭──────────────────────────────────────────────────────────────╮
  │ CAPTURE_SHELL_TIOCTL                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief capture_shell_tioctl() - capture shell terminal settings
    @ingroup screen_io
    @return - true on success
    @details - captures terminal settings for stdin, stdout, and stderr */
bool capture_shell_tioctl() {
    if (f_have_shell_tioctl)
        return true;
    fflush(NULL);
    tcgetattr(0, &shell_in_tioctl);
    tcgetattr(1, &shell_out_tioctl);
    tcgetattr(2, &shell_err_tioctl);
    f_have_shell_tioctl = true;
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ RESTORE_SHELL_TIOCTL                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief restore_shell_tioctl() - restore shell terminal settings
    @ingroup screen_io
    @return - true on success
    @details - restores terminal settings for stdin, stdout, and stderr */
bool restore_shell_tioctl() {
    if (!f_have_shell_tioctl)
        return false;
    fflush(NULL);
    tcsetattr(0, TCSANOW, &shell_in_tioctl);
    tcsetattr(1, TCSANOW, &shell_out_tioctl);
    tcsetattr(2, TCSANOW, &shell_err_tioctl);
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ CAPTURE_PROGRAM_TIOCTL                                       │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief capture_program_tioctl() - capture program terminal settings
    @ingroup screen_io
    @return - true on success
    @details - captures terminal settings for stdin, stdout, and stderr */
bool capture_program_tioctl() {
    if (f_have_program_tioctl)
        return true;
    fflush(NULL);
    tcgetattr(0, &program_in_tioctl);
    tcgetattr(1, &program_out_tioctl);
    tcgetattr(2, &program_err_tioctl);
    f_have_program_tioctl = true;
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ RESTORE_PROGRAM_TIOCTL                                       │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief restore_program_tioctl() - restore program terminal settings
    @ingroup screen_io
    @return - true on success
    @details - restores terminal settings for stdin, stdout, and stderr */
bool restore_program_tioctl() {
    if (!f_have_program_tioctl)
        return false;
    fflush(NULL);
    tcsetattr(0, TCSANOW, &program_in_tioctl);
    tcsetattr(1, TCSANOW, &program_out_tioctl);
    tcsetattr(2, TCSANOW, &program_err_tioctl);

    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ SET_SANE_TIOCTL                                              │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief set_sane_tioctl() - set terminal to sane settings for C-MENU
    @ingroup screen_io
    @param t_p - pointer to termios structure to modify
    @return - true on success
     @details - sets terminal to sane settings for C-MENU applications */
bool set_sane_tioctl(struct termios *t_p) {
    fflush(NULL);
    tcgetattr(0, t_p);
    t_p->c_iflag &= ~(IGNBRK | BRKINT | PARMRK | INPCK | ISTRIP | INLCR |
                      IGNCR | ICRNL | IXON | IXOFF);
    t_p->c_iflag |= IUTF8;
    t_p->c_oflag |= OPOST | ONLCR;
    t_p->c_lflag &= ~(ECHO | ECHONL | ICANON | IEXTEN);
    t_p->c_lflag |= (ISIG | ICANON | IEXTEN | ECHO | ECHOE | ECHOK);
    t_p->c_cflag &= ~(CSIZE | PARENB);
    t_p->c_cflag |= CS8 | CLOCAL | CREAD;
    fflush(NULL);
    tcsetattr(0, TCSANOW, t_p);
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ MK_RAW_TIOCTL                                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief mk_raw_tioctl() - set terminal to raw mode
    @ingroup screen_io
    @param t_p - pointer to termios structure to modify
    @return - true on success
    @details - unlike cfmakeraw(), this leaves ISIG enabled.
    cfmakeraw() disables ISIG, which prevents C-MENU from handling
   signals like Ctrl-C. Instead of using cfmakeraw(), we manually set the
   terminal to raw mode while leaving ISIG enabled.
    The following code is equivalent to cfmakeraw() but with ISIG left
   enabled:
    @code
    t_p->c_iflag &= ~(IGNBRK | BRKINT | PARMRK | INPCK | ISTRIP | INLCR |
                   IGNCR | ICRNL | IXON | IXOFF);
    t_p->c_lflag &= ~(ECHO | ECHONL | ICANON | IEXTEN);
    t_p->c_cflag &= ~(CSIZE | PARENB);
    t_p->c_cflag |= CS8 | CLOCAL;
    @endcode
   */
bool mk_raw_tioctl(struct termios *t_p) {
    fflush(NULL);
    tcgetattr(0, t_p);
    t_p->c_lflag |= ISIG;
    t_p->c_lflag &= ~(ECHO | ICANON);
    t_p->c_cc[VMIN] = 1;
    t_p->c_cc[VTIME] = 0;
    fflush(NULL);
    tcsetattr(0, TCSAFLUSH, t_p);
    fflush(NULL);
    tcgetattr(2, t_p);
    t_p->c_lflag |= ISIG;
    t_p->c_lflag &= ~(ECHO | ICANON);
    t_p->c_cc[VMIN] = 1;
    t_p->c_cc[VTIME] = 0;
    fflush(NULL);
    tcsetattr(2, TCSAFLUSH, t_p);
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ DI_GETCH                                                     │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief get single character from terminal in raw mode
    @ingroup screen_io
    @return - the character read from terminal
    @details intended to be used when program is not active
    @note restores terminal settings before returning

 */
char di_getch() {
    struct termios org_tioctl, new_tioctl;
    char buf;

    fflush(NULL);
    if (tcgetattr(2, &org_tioctl) == -1) {
        fprintf(stderr, _("\ndi_getch: tcgetattr failed\n"));
        return (0);
    }
    new_tioctl = org_tioctl;
    new_tioctl.c_lflag &= ~(ECHO | ICANON);
    new_tioctl.c_cc[VMIN] = 1;
    new_tioctl.c_cc[VTIME] = 0;
    fflush(NULL);
    tcsetattr(2, TCSAFLUSH, &new_tioctl);
    read(2, &buf, 1);
    fflush(NULL);
    tcsetattr(2, TCSAFLUSH, &org_tioctl);
    return (buf);
}
