---
title: "C-Menu"
section: 1
header: User Manuals
footer: C-Menu Version 0.2.9
author: Bill Waller
date: June 2026
---

# NAME C-Menu Application Builder

menu

# SYNOPSIS

Usage: [menu] [form] [pick] [view] [OPTION...] [INPUT] [OUTPUT] [HELP] [ARG4] [ARG5]
[-DWk?V] [-a file_spec] [-C number] [-L number] [-n number]
[-o file_spec] [-X number] [-Y number] [-A file_spec]
[-c file_spec] [-d file_spec] [-H file_spec] [-i file_spec]
[-R file_spec] [-S file_spec] [-T text] [-w seconds] [-e bool]
[-j bool] [-s bool] [-x bool] [-f char] [-N[bool]] [-t number]
[-u text] [--f_dump_config] [--f_write_config]
[--minitrc=file_spec] [--parent_cmd] [--cols=number]
[--lines=number] [--select_max=number] [--out_spec=file_spec]
[--begx=number] [--begy=number] [--cmd_all=file_spec]
[--cmd=file_spec] [--mapp_spec=file_spec] [--help_spec=file_spec]
[--in_spec=file_spec] [--receiver_cmd=file_spec]
[--provider_cmd=file_spec] [--title=text] [--wait_timeout=seconds]
[--f_erase_remainder=bool] [--f_strip_ansi=bool]
[--f_squeeze=bool] [--f_ignore_case=bool] [--fill_char=char]
[--f_ln=bool] [--tab_stop=number] [--brackets=text]
[--bg_clr_x=hex_clr] [--bo_clr_x=hex_clr] [--fg_clr_x=hex_clr]
[--ln__bg_clr_x=hex_clr] [--ln_clr_x=hex_clr] [--blue_gamma=float]
[--gray_gamma=float] [--green_gamma=float] [--red_gamma=float]
[--bblack=hex_clr] [--bblue=hex_clr] [--bcyan=hex_clr]
[--bgreen=hex_clr] [--black=hex_clr] [--blue=hex_clr]
[--bmagenta=hex_clr] [--bred=hex_clr] [--bwhite=hex_clr]
[--byellow=hex_clr] [--cyan=hex_clr] [--editor=text]
[--green=hex_clr] [--magenta=hex_clr] [--red=hex_clr]
[--white=hex_clr] [--yellow=hex_clr] [--mapp_data=directory]
[--mapp_help=directory] [--mapp_home=directory]
[--mapp_msrc=directory] [--mapp_user=directory] [--help] [--usage]
[--version] [INPUT] [OUTPUT] [HELP] [ARG4] [ARG5]

# DESCRIPTION

C-Menu is an integrated suite of terminal based user interface components and utilities. The primary user interface components are:

- menu

- form

- pick

- view

# ANCILLARY COMPONENTS

- lf - lightning-fast file finder

- rsh - Root Shell Helper

- ckeys is a utility for displaying key bindings.

- stripansi - a utility for stripping ANSI escape codes from text.

- iloan - a utility for calculating installment loan variables

- amort - a utility for calculating amortization schedules

# COMPONENTS

CMenu is a single binary file that functions as menu, form, pick, view, or ckeys
depending on the name used to invoke it. This is accomplished by creating
symbolic links to the CMenu binary file with the names menu, form, pick, view, and ckeys. When CMenu is invoked, it checks the name used to invoke it and behaves accordingly.

The motivation for this design is economy of space, simplicity of installation, and better performance. Before combining the components, each required almost as much space as the composite. Because of heavy modularization, each component shares most of its working parts with the others. The single binary saves space, eliminates the need to load separate executables, and provides the same capabilities with much faster direct function calls.

# OPTIONS

GEOMETRY

By default, C-Menu determines the size and position of the Window based on
content and terminal size. The following options allow you to specify the
location and size of Windows, but C-Menu may override if the specified
geometry is too large for the terminal.

-Y, --begy=number

    The terminal line on which the top of the Window is placed.

-X, --begx=number

    The terminal column on which the left side of the Window is placed.

-C, --cols=number

    Window width in columns.

-L, --lines=number

    Window height in lines.

-T, --title=text

    Window title displayed on the top line of the window.

CONFIGURATION MANAGEMENT

C-Menu Menu, Form, Pick, and View read configuration data from $CMENU_HOME/.minitrc. The following options allow you to write configuration data to a file or read configuration data from a file other than $CMENU_HOME/.minitrc.

-D, --f_dump_config

    Write configuration data to $CMENU_HOME/minitrc.dmp

-W, --f_write_config

    Write resident configuration to $CMENU_HOME/minitrc. This file may be
    used as a backup configuration, used as a tmplate for new configurations
    or used to transfer resident configuration to other machines. Copy it to
    $CMENU_HOME/.minitrc to make it your active configuration.

-a, --minitrc=file_spec

    Read configuration from file_spec instead of $CMENU_HOME/.minitrc.

INPUT/OUTPUT

    Input and output for C-Menu Form, Pick, and View may utilize files,
    standard IO, passing arguments through direct execution, or in the
    near future network connections.

-o, --out_spec=file_spec

    Form and Pick write output to file_spec instead of stdout.

-d, --mapp_spec=file_spec

    Description files determine the operational characteristics of C-Menu
    Menu and Form components. In the example C-Menu application, these files are
    stored in $CMENU_HOME/menuapp/msrc. Any file names may be used, but it
    may be useful to append .m to menu description files and .f to form
    description files.

-H, --help_spec=file_spec

    Help files provide text that is displayed in the help window. In the
    example C-Menu application, these files are stored in
    $CMENU_HOME/menuapp/help. Any file names may be used, but it may prove
    convenient to append .help to help files. Conventionally, source help
    files are designated with the extension _help.

-i, --in_spec=file_spec input spec

    C-Menu Form, Pick, and view may read input from file_spec.

DIRECTORIES

--mapp_data=directory

    In the example C-Menu application, this directory is
    $CMENU_HOME/menuapp/data. It contains data files used by the application.
    C-Menu Form may read data from files in this directory to populate
    fields.

--mapp_help=directory

    In the example C-Menu application, this directory is
    $CMENU_HOME/menuapp/help. It contains context sensitive help files used
    by the application. C-Menu Form, Pick, and View may read help from files in this directory.

--mapp_home=directory

    In the example C-Menu application, this directory is
    $CMENU_HOME/menuapp. It contains the msrc, help, and data directories.

--mapp_msrc=directory

    In the example C-Menu application, this directory is
    $CMENU_HOME/menuapp/msrc. It contains menu and form description files.

--mapp_user=directory

    In the example C-Menu application, this directory is
    $CMENU_HOME/menuapp/user. It may be used to store user specific data.

COMMANDS

-A, --cmd_all=file_spec

    This command will be provided to view's command processor for immediate
    execution on startup. It may be used to set View options or execute any other and recognized by the view command processor. For example, "/pattern"
    would search for pattern on startup.

-c, --cmd=file_spec

    This command may be executed at arbitrary points during various events.
    For example, Form may use a -c command to execute an SQL query to
    provide information related to the current form. The presence of these
    command hooks will be doumented with each feature for which it is used.

-R, --receiver_cmd=file_spec

    A receiver is an executable file that reads its input from piped
    output of the calling program. This is not a named pipe or a
    network connection, but a direct connection between the calling
    program and the receiver.

-S, --provider_cmd=file_spec

    A provider is the inverse of a receiver, that sends output to the
    calling program. The calling program receives input from the piped
    output of the provider program. This is not a named pipe or a
    network connection, but a direct connection between the calling
    program and the provider.

-w, --wait_timeout=seconds

    Determines how long to wait for IO before timing out. This feature is
    useful when using receiver and provider commands, but it may also be used for
    file IO. If the timeout is reached, the pick engine will display a countdown
    window indicating that it is waiting for IO, and the user may choose to cancel the process or continue waiting in timeout intervals.

GENERAL

-e, --f_erase_remainder=bool

    Form: When finished entering or editing a field, the user can press the Tab key to move to the next field, or Shift+Tab to move to the previous field. Pressing Enter will also move to the next field. However, the tab and enter keys work differently depending on the setting of the configuration flag, "f_erase_remainder". When set to true, pressing the enter key will accept the field and erase any remaining characters above and to the right of the cursor, while pressing tab will move to the next field without erasing any characters. When "f_erase_remainder" is not set to true, pressing the enter key will accept the field without erasing any characters.

-j, --f_strip_ansi=bool

    View: When writing output, always strip ANSI escape codes from text.

-s, --f_squeeze=bool

    View: When writing output, replace multiple blank lines with a single blank line.

-x, --f_ignore_case=bool

    View: Ignore case when searching withing view.

-f, --fill_char=char

    Form: When filling unused space in fields, use char instead of space. The
    underscore character is commonly used for this purpose.

-N, --f_ln[=bool]

    View: Display line numbers in the left margin of the view. The default setting
    for f_ln s normally false, but f_ln may be set to true in the C-Menu
    configuration file ($HOME/menuapp/.minitrc), which will cause View to display
    line numbers by default. If you want to override the configuration file
    setting, you may use -Nt to turn line numbers on or -Nf to turn line numbers
    off.

-t, --tab_stop=number

    View: When writing output, replace tab characters with the appropriate number
    of spaces. The default setting for tab_stop is 4, but it may be set to a
    different value in the C-Menu configuration file ($HOME/menuapp/.minitrc). If
    you want to override the configuration file setting, you may use -t1 to set
    the number of spaces per tab.

-u, --brackets=string

    Form encloses fields, in the columns immediately before and after each
    field, on the left with the first character of the string and on the right
    with the second character of the string. The default setting for brackets is
    "[]", but it may be set to a different value in the C-Menu configuration file ($HOME/menuapp/.minitrc). If you want to override the configuration file setting, you may use -u"{}" to enclose fields in curly braces instead of square brackets.

-k, --parent_cmd

    This is the command that started the parent process.

-n, --select_max=number

    Number of selections allowed, 0 for unlimited. Once the user has
    selected the maximum number of items, the pick engine will proceed
    as if the user had pressed enter.

## THEME

    C-Menu Menu, Form, Pick, and View use color pairs to determine the foreground and background colors for various elements of the user interface. The following options allow you to specify the colors used in these color pairs. Colors are specified as hexadecimal RGB values in the format #RRGGBB.

    The color options available on the command line are preceeded by "--"
    below. However, all options may be specified in the C-Menu configuration file ($HOME/menuapp/.minitrc) without the "--" prefix. For example, "nt_fg=#00ff00"
    would set the normal foreground color to bright green.

        nt_fg=hex_clr           normal foreground
        nt_bg=hex_clr           normal background
        nt_rev_fg=hex_clr       normal reverse foreground
        nt_rev_bg=hex_clr       normal reverse background
        nt_hl_fg=hex_clr        normal highlight foreground
        nt_hl_bg=hex_clr        normal highlight background
        nt_hl_rev_fg=hex_clr    normal highlight reverse foreground
        nt_hl_rev_bg=hex_clr    normal highlight reverse background

      --bg_clr=hex_clr          background
      --bg_clr_x=hex_clr        background
      --bo_clr_x=hex_clr        border
      --fg_clr_x=hex_clr        foreground

      --ln_clr_x=hex_clr        line number foreground
      --ln__bg_clr_x=hex_clr    line number background

## GAMMA

      --blue_gamma=float     blue_gamma (View)
      --gray_gamma=float     gray gamma (View)
      --green_gamma=float    green gamma (View)
      --red_gamma=float      red gamma (View)

## STANDARD COLORS

      --bblack=hex_clr       bright black (#7f7f7f)
      --bblue=hex_clr        bright blue (#00cfFF)
      --bcyan=hex_clr        bright cyan (#00FFFF)
      --bgreen=hex_clr       bright green (#00FF7f)
      --black=hex_clr        black (#000000)
      --blue=hex_clr         blue (#0000FF)
      --bmagenta=hex_clr     bright magenta (#FF00FF)
      --bred=hex_clr         bright red (#FF3737)
      --bwhite=hex_clr       bright white (#FFFFFF)
      --byellow=hex_clr      bright yellow (#FFeF00)
      --cyan=hex_clr         cyan (#00dfdf)
      --editor=text          default editor
      --green=hex_clr        green (#00cf00)
      --magenta=hex_clr      magenta (#9f009f)
      --red=hex_clr          red (#bf0000)
      --white=hex_clr        white (#d0d0d0)
      --yellow=hex_clr       yellow (#efbf00)

-?, --help Give this help list
--usage Give a short usage message
-V, --version Print program version-?, --help

    Give this help list

--usage

    Give a short usage message

-V, --version

    Print program version

A space after short options is optional. For example, -s10M and -s 10M are both valid.

Option arguments may be ganged. For example, to list all files, directories, and
links, you can use -t f -t d -t l or -tfdl.

Mandatory or optional arguments to long options are also mandatory or optional
for any corresponding short options.

# FUNCTION CALL VS DIRECT EXECUTION VS SHELL

There are three ways to launch applications from within C-Menu:

1. Function Calls: Menu, Form, Pick, and View are integral to the C-Menu binary
   file and are launched by calling the appropriate function within the C-Menu code.
   This is by far, the most efficient way to launch applications, often with
   response times of less than one millisecond.

2. Direct Execution: C-Menu provides the capability to launch external applications
   directly, rather than through an interposing shell. Response times for direct execution are often in single digit milliseconds, depending on the application being launched.

3. Shell: C-Menu also provides the capability to launch external applications through
   a shell, which allows you to use shell syntax for pipelines and other features of the shell. Response times for launching applications through a shell are typically in the range of 100 milliseconds or more, depending on the application being launched and the complexity of the shell command.

Every cmenu command is a function call. C-Menu Menu, Form, Pick, and View are launched entirely by function calls. Many external programs can be launched by direct execution,from menu command lines or -S, -R, or -c options, and it is just as easy to launch external programs through a shell when shell features are needed.

# EXAMPLES

Starting Programs in C-Menu:

Function Call (very fast):

```cmenu
    !menu diag.m
```

In the menu command above, menu is a pure function call. There is no direct
execution or interposing shell. This is very fast.

---

```cmenu
!form iloan.f -i iloan.dat -S iloan -R "view -L60 -C62 -Nf -S \"amort %%\"" -o iloan.dat
```

Sometimes you may need to launch multiple programs, each using a different method. The menu command above combines four executables in concert to produce the end result.

    Form is a pure function call.

    iloan: direct execution as a result of Form's -S option, which opens a pipeline from iloan's output to Form's input.

    View: started with direct execution by Form's -R option.

    amort: started by direct execution as View's -S option, which is compiled by replacing "%%" with iloan's output. A pipeline is opened from amort's output to View's input and displayed by View.

Form, iloan, View, and amort, each providing a discrete piece of functionality, are combined in a way that allows them to work together seamlessly. It may seem
complicated at first, but the real hurdle is accepting the simplicity with which
such workflows can be created.

---

First

```cmenu
    !pick -S ls
```

In the command above, pick is a function call, but ls is launched as an external application through direct execution, and its output is piped directly to pick without the involvement of a shell.

```cmenu
    !exec sh -c "ls | pick"
```

or

```cmenu
    !exec select_files.sh
```

where select_files.sh is as follows:

```bash
    #!/bin/bash
    ls | pick
```

Explanation: The first command will work fine from a shell, but it will not work
with C-Menu direct execution. C-Menu direct execution allows the developer to avoid the overhead and exposure of creating a shell to execute commands, so it does not use the shell syntax for creating pipelines. C-Menu direct execution does provide support for input and output pipelines using provider (-S) and receiver (-R) options instead of pipe symbols.

Of course, there are times when using a shell is more practical, and C-Menu
provides that capability as well. To execute a command using the shell, simply use the name of the shell script as the argument to the -S or -R option.

    pick -S "my_shell_script.sh"

You won't get the benefit of direct execution, but you will be able to use the shell syntax for pipelines and other features of the shell.

With direct execution, C-Menu does provide basic shell-like conveniences such as
tilde expansion for file names and file location using the PATH environment
variable.

# CMENU MENU COMMAND SYNTAX

All menu command lines begin with an exclamation point followed by the name of function call:

!menu [menu description file]

    reads the specified menu description file, parses it, and displays a menu.

!form [form description file] [OPTIONS]

    reads the specified form description file, parses it, and displays a form.

!pick [INPUT] [OPTIONS]

    displays a pick window containing a collection of objects derived from INPUT.

!view [INPUT_FILE] [OPTIONS]

    displays the contents of INPUT_FILE in a view window.

!exec [COMMAND]

    executes the specified command directly unless a shell is specified  using the shell.

!dexe [COMMAND]

# EXAMPLES

To start menu, reading the main.m description file:

    menu main.m

If the file, main.m is found in the current directory, it will be used.
Otherwise, C-Menu will look for main.m in $CMENU_HOME/menuapp/msrc. If the file is not found in either location, menu will exit with an error message.

---

To start menu, reading the main.m description file from an arbitrary location:

    menu -d /path/to/main.m

---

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
