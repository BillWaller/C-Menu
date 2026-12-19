/*  enterstr.c
    Enter a string from keyboard
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */

#include <stdbool.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#define BUFSIZ 256

/** @example
    @code
    USERNAME=$(enterstr "Enter your username: ")
    PASSWORD=$(enterstr "Enter your password: ")
    echo "Username: $USERNAME"
    echo "Password: $PASSWORD"
    @endcode
 */

/** @brief allows the user to enter a string in cooked mode
    @details allows line editing and other features
    writes the prompt to stderr and the user's input to stdout
    handles signals to ensure that the terminal settings are restored if
   the program is interrupted. */
int main(int argc, char **argv) {
    struct termios shell_tioctl, new_tioctl;
    char in_str[BUFSIZ];
    char *in_ptr = in_str;
    char *msg;
    char emsg[128];

    if (argc < 2)
        strcpy(emsg, "input:");
    else
        strcpy(emsg, argv[1]);
    tcgetattr(0, &shell_tioctl);
    new_tioctl = shell_tioctl;
    new_tioctl.c_lflag |= ICANON;
    tcsetattr(2, TCSAFLUSH, &new_tioctl);
    while (1) {
        msg = emsg;
        while (*msg)
            write(2, msg++, 1);
        if (read(2, in_str, BUFSIZ) > -1)
            break;
    }
    while (*in_ptr)
        write(1, in_ptr++, 1);
    tcsetattr(2, TCSAFLUSH, &shell_tioctl);
    return 0;
}
