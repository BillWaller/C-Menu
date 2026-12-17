/*  file enterchr.c
    brief Enter a single character from keyboard
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */

// #include "include/cm.h"
#include <fcntl.h>
#include <stdbool.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#ifdef __USE_GNU_GETTEXT
#include <libintl.h>
#define _(String) gettext(String)
#define gettext_noop(String) String
#define N_(String) gettext_noop(String)
#else
#define _(String) (String)
#define N_(String) String
#define textdomain(Domain)
#define bindtextdomain(Package, Directory)
#endif

/** @example
    @code
    key=$(enterchr "Are you sure?: ")
    # echo $key displays the answer and advances to the next line. If you want to
    # display the answer and stay on the same line, use echo -n $key
    echo $key
    if [ "$key" = "Y" ] || [ "$key" = "y" ]; then
        echo "You entered Y"
    else
        echo "You did not enter Y"
    fi
    @endcode
 */

/** @brief Capture the current terminal settings for later restoration.
    @details can be used in scripts to get a single character response from a
    user. For example: response=$(./enterchr "Enter Y or N: ") if [ "$response"
    = "Y" ]; then echo "You entered Yes" else echo "You entered No" fi
    This function saves the current terminal settings into a global
   variable so that they can be restored later. It should be called before
   modifying the terminal settings to ensure that the original settings can be
   restored when the program exits or is interrupted.
 */
int main(int argc, char **argv) {
    char c = 'Y';
    char *msg;
    char emsg[128];
    struct termios shell_tioctl, raw_tioctl;
    struct termios *t_p = &raw_tioctl;
    if (argc < 2)
        strcpy(emsg, _("Press any key"));
    else
        strcpy(emsg, argv[1]);
    tcflush(0, TCOFLUSH);
    tcgetattr(0, &shell_tioctl);
    raw_tioctl = shell_tioctl;
    tcgetattr(0, t_p);
    t_p->c_lflag |= ISIG;
    t_p->c_lflag &= ~(ECHO | ICANON);
    t_p->c_cc[VMIN] = 1;
    t_p->c_cc[VTIME] = 0;
    tcsetattr(0, TCSAFLUSH, t_p);
    while (1) {
        msg = emsg;
        while (*msg) {
            write(2, msg++, 1);
        }
        if (read(0, &c, 1) > 0) {
            write(1, &c, 1);
            break;
        }
    }
    tcsetattr(0, TCSAFLUSH, &shell_tioctl);
    if (c == (char)0x1b)
        return (1);
    return (0);
}
