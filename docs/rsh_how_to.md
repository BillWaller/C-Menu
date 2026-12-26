![rsh](../screenshots/C-Menu_rsh_hdr.png)
# RSH Introduction

Rsh is a command line utility that gives you root authority in the blink of an
eye and lets you drop back to user mode just as quickly. With rsh, you can run
commands as root, including a root shell, without having to log in as root or use sudo. Because the rsh executable is kept in your secure user directory, it is not executable by anyone else. If you want more security, rsh supports configurable PAM authentication.

---
## RSH Setup

When a non-privileged user runs rsh, it runs the command specified with root
privileges. If a command is not specified, the default is to spawn a root shell.

To integrate rsh into your shell environment, you can add helper functions
to your shell's startup file (e.g., .bashrc, .zshrc, etc.). The following
example is for bash, but you can adapt it to your preferred shell.

```bash
xx() {
    file "$CMENU_HOME"/bin/rsh | grep setuid >/dev/null 2>&1
    if [ "$?" = "0" ]; then
        "$CMENU_HOME"/bin/rsh
    else
        echo "Error: rsh not found or not setuid. Contact System Administrator."
        exit 1
    fi
}
x() { exit >/dev/null 2>&1; }
q() { exit >/dev/null 2>&1; }
```

Once the above modifications are made to your shell's startup file, you can
enter a root shell by typing "xx"<enter> in your terminal. You can exit the root shell
by typing "x"<enter> or "q"<enter>.

The x() function is especially useful when you have nested shells and want
to exit multiple levels without cluttering the terminal with exit messages.

To indicate your privilege level, you can set a green prompt for normal users, and red for root. The red prompt reminds you that you have root authority and should be careful. It also helps you remember to exit the root shell when you are done. Of course, you can customize the prompt to your liking, but an obvious indicator of privilege level is highly recommended.

```
export PS1="\[\e[1;32m\]\u@\h(\l)\W▶\[\e[0m\]"
export XUSER="$(id -un)"
[ "$XUSER" = "root" ] && export PS1="\[\e[1;31m\]\u@\h(\l)\W▶\[\e[0m\]"
```

## What does rsh stand for?

Some have suggested that rsh stands for "remote shell" or "root shell helper". The name is not an acronym, but rather a play on words. It is derived from two expressions, first the pirate vibe,"Arrr", and the second, "shh", as in "shh, be quiet".
The combination of these two expressions gives us "rsh", which is a fun and memorable name for a command line utility that gives you root authority, but which you shouldn't advertise because of the security implications.

---
## Example Use Case - make install

Below is an example of the recommended procedure for temporarily assuming root
authority to run make install.

The user commands are minimal and instant, so they blend seamlessly into your
workflow. After using them a few times, you will find that they become second nature.

```bash
xx
make install
x
```

![rsh how to](../screenshots/rsh_how_to.png)


