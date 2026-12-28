---
title: "rsh"
section: 1
header: User Manuals
footer: C-Menu Version 0.2.9
author: Bill Waller
date: June 2026
---

# NAME

rsh - Root Shell Helper

# SYNOPSIS

rsh [-i] [-D] [COMMAND_ARGUMENTS...]

# DESCRIPTION

Rsh is a utility that runs commands with root privileges. If no command is specified, Rsh starts an interactive shell with root privileges. Rsh doesn't ask for a password. It doesn't interrupt your rhythm, and you don't miss a beat. As fast as you can type, Rsh switches to root, and all you notice is that the name and color of the next prompt changes. Rsh retains the user's environment, including the current working directory, and any environment variables that were set before invoking rsh.

# NOTE

Throughout this manual, you will see references to "user_name". This is a placeholder for the actual username of the user who has installed C-Menu. When you see "user_name", replace it with the actual user name to ensure that the instructions and commands work correctly on your system.

# ROOT SHELL

rsh launches the shell specified in the SHELL environment variable, preserving
the user's environment.

# SHELL MODE

The shell is started with the -i (interactive) option and executes /etc/profile and
~/.bashrc if those files exist and are readable. 

# ROOT AUTHORITY

C-Menu build installs rsh with root ownership and the setuid bit turned on. This
means that when a user executes rsh, it runs with the privileges of the root user, allowing it to perform actions with elevated permissions.

Although useful, this feature must be used with caution, as it can potentially be exploited if not properly secured. The first line of protection is inherent to the OS. Before you install rsh, make sure the target directory is secure, removing write and execute permissions from all but trusted users. If rsh is not owned by root with its setuid bit turned on, it is no more dangerous than any other shell binary. Only the root user can install rsh with root ownership and the setuid bit turned on.

We will assume the person who installed C-Menu is a trusted user, who understands the implications and takes the necessary precautions to secure the rsh binary and limit its usage to authorized users. While there are compelling reasons for top-level administrators and developers to have and use rsh, there is no case for allowing unrestricted access.

# USER ENVIRONMENT VARIABLE

Some operations require USER=root to function properly as root. Accordingly,
USER is set to root. Additionally, XUSER is also set to root.

# RED ROOT PROMPT

Administrators and developers need root access frequently in the normal course of their work. The best practice is to operate with root privileges only as required to accomplish specific tasks and minimize exposure to potentially destructive mistakes.

First, define the following functions in your shell's initialization file. The xx function checks to see if rsh is owned by root with its setuid bit turned on. If so, it executes rsh and you are now operating with root privileges. The x function exits the root shell and returns you to normal user mode.

```bash
xx() {
    file "$HOME"/menuapp/bin/rsh | grep setuid >/dev/null 2>&1
    if [ "$?" = "0" ]; then
        "$HOME"/menuapp/bin/rsh "$@"
    fi
}
x() { exit >/dev/null 2>&1; }
q() { exit >/dev/null 2>&1; }
```

If you are a normal user, the prompt is green. If you are root, the prompt is orange. The prompt is set using an ANSI SGR escape sequence in your shell's initialization file as follows:

```bash
# Set the prompt to green for normal users and orange for root users
export PS1="\[\e[1;32m\]\u@\h(\l)\W▶\[\e[0m\]"
export XUSER="$(id -un)"
[ "$XUSER" = "root" ] && export PS1="\[\e[1;38;2;255;127;0m\]\u@\h(\l)\W▶\[\e[0m\]"
```

It doesn't have to be orange, but it should be a prominent color that is easily
distinguishable from the normal user prompt.

```bash
user@node(2)src▶xx
root@node(2)src▶do_some_root_stuff
root@node(2)src▶x
user@node(2)src▶
```

    1. Type xx<enter> and you get a red root prompt. You have root privileges.
    2. Type x<enter> and your user prompt returns in its normal color. You now have normal user privileges.

# RESTRICT ACCESS TO RSH

Distribute fully enabled rsh binaries only to trusted users who need administrative access to accomplish their work. Set appropriate file permissions and use access control lists (ACLs) if necessary. For example, you can set the permissions to allow only specific users or groups to execute rsh:

    chmod 4750 /home/user_name/menuapp/bin/rsh
    chown root:admin_group /home/user_name/menuapp/bin/rsh

# MONITOR RSH USAGE

Regularly monitor the usage of rsh to detect any unauthorized access or suspicious activity. This can be done by reviewing system logs and using intrusion detection systems (IDS) to identify potential threats. If you have systemd, use journalctl to audit rsh usage as follows:

    journalctl -r /home/user_name/menuapp/bin/rsh

Requires rsh to be built with -DRSH_LOG

# PAM

To mitigate potential vulnerabilities associated with rsh, it is crucial to follow secure practices when using and managing the rsh binary. This includes restricting access to the binary, monitoring its usage, and configuring it to use additional security measures such as PAM (Pluggable Authentication Modules) or ACL (access control lists).

rsh can be configured to use Pluggable Authentication Modules (PAM) for additional security. This allows for more flexible authentication methods and can help prevent unauthorized access.

```PAM
# /etc/pam.d/rsh-auth
auth required pam_env.so
```

Requires rsh to be built with -DRSH_PAM

# USAGE

    rsh [-i] [-D2] [COMMAND_ARGUMENTS...]

# OPTIONS

    -i  interactive shell

        rsh starts a login shell by default.

    -D2  display result of authentication

        By default, rsh does not display the result of the authentication process. This option enables the display of authentication results, which can be useful for debugging or verifying that the authentication process is working correctly.

# EXAMPLES

To start a login shell:

    rsh

To start an interactive root shell:

    rsh -i

To execute a command with root privileges:

    rsh vi /etc/passwd

# REPORTING BUGS

Report bugs to <billxwaller@gmail.com>.

# COPYRIGHT

Copyright © 2026 Bill Waller.

# LICENSE

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to use,
copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the
Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

# SEE ALSO

C-Menu Menu, Form, Pick, View, RSH, C-Keys

```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
