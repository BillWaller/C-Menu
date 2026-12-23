![C-Menu Introduction](screenshots/C-Menu-Introduction.png)

# C-Menu - User Interface Toolkit

## The Basics

C-Menu is a fast, modular toolkit for building terminal-based user interfaces on Linux. Its components can be combined to create responsive menus, forms, pick lists, viewers, file-finding workflows, and administrative tools without the overhead of a heavyweight GUI stack. And, with C-Menu, you can build applications without ever touching a single line of C code. The C-Menu components are designed to be combined with shell scripts, external commands, and other utilities to create powerful workflows that are easy to use and easy to maintain. And, C-Menu's learning curve is gentle enough that even hobbyists with no programming background can be completing menu driven front-ends in an afternoon.

You can take a group of programs or scripts and turn them into a menu-driven
application in minutes, with no C code. You can let users pick from lists or
fill out forms, and then dispatch the results to other programs or scripts. You can even use C-Menu to build a complete application with multiple menus, forms, pick lists, and viewers, all without writing a single line of C code.

C-Menu is written in C and designed for speed. It just snaps. It works well for developer tools, system administration workflows, kiosk-style interfaces, and resource-constrained environments. There is simply no easier or faster way to build useful, powerful, portable, and efficient TUI applications.

Because C-Menu uses the Uniform Abstraction Layer for User Interfaces (UAL_UI), you don't have to choose between the battle-tested NCurses backend or the more modern and feature-rich Notcurses backend. You get both.

## For More Advanced Developers

For more sophisticated developers, complex applications can be be built using the C-Menu and UAL_UI APIs. These APIs are fully integrated with modern editors and IDEs. As you type C-Menu and UAL_UI function names, you automatically get auto-completion and inline documentation, making it easy to learn and use. That's why C-Menu is an indispensable tool for skill levels ranging from shell script hobbyists to professional developers and system administrators.

The UAL_UI abstracts away the arcane nuances of back-end user interface libraries and gives you access to high-level capabilities, so you can focus on building your application rather than the underlying implementation. C-Menu is full of practical examples and documentation to jump-start your trek into building high performance, user friendly applications.

---

## lf - File Finder

![lf](screenshots/lf_banner.png)

lf is included with the C-Menu distribution, and also under a separate github
repository at Bill Waller's github page.

[Introduction to the lf File Finder](docs/lf.md)

[lf Manual Page](docs/lf.1.md)

---

## Uniform Abstraction Layer for User Interfaces

![Uniform Abstraction Layer for User Interfaces](screenshots/UAL_UI_header.png)

C-Menu has fully integrated the new Uniform Abstraction Layer (UAL) for UI Backends. Currently, NCurses and Notcurses are fully supported, and additional backends such as GTK and qt can be added in the future. The UAL allows C-Menu to provide a consistent interface across different terminal environments, while also enabling advanced features such as mouse support, color management, and improved performance. This makes C-Menu more versatile and adaptable to a wider range of use cases.

The core C-Menu components are visually and functionally identical across both NCurses and Notcurses backends, and the same code drives both backends through the UAL. This means that you can develop your application using the Notcurses backend, and then deploy it using the NCurses backend without any changes to your code. This is a powerful feature that allows you to take advantage of the advanced features of Notcurses during development, while still being able to deploy your application on systems that only support NCurses.

The UAL_UI is currently included in the C-Menu source code under the directory
"C-Menu/src/ui" and a header file, "C-Menu/src/include/ui_backend.h". It will
eventually be moved to a separate repository and distributed as a standalone library. 

For more in-depth information:

[UAL_UI User Guide](docs/UAL_UI_USER.md)

[UAL_UI API Reference](docs/UAL_UI_API.md)

---

## Preview Screenshots

The screenshot below uses the C-Menu components, Menu, lf, Pick, and View to show off the new UAL_UI. This demonstrates how the components of C-Menu can be combined to create a powerful and flexible user interface that is both visually appealing and highly functional. The screenshot shows a menu-driven application that allows the user to navigate through a file system, select files, and view their contents. This demo is available in Main menu, "menuapp/msrc/main.m" of the C-Menu example menuapp directory under "Edit Photos".

To use this demo, you will need to have a directory containing a mix of files, including images in the directory from which you start C-Menu. The great thing about C-Menu is that you can use any directory you want for this demo, simply by editing the "~/menuapp/msrc/main.m" file and specifying the directory of your choice.

Once you start the demo, you will see a menu with the option to "Edit Photos". Selecting this option will launch the lf file finder, which will display a list of files in the specified directory. As you move the selector bar, the highlighted files are opened in a preview window just below the Pick window. Once you have made your selection, press the space bar to open the selected file in in gimp.

No doubt, you can create something better. Just write a simple shell script to open the selected file with an appropriate application based on the file extension or magic number, modify ~/menuapp/msrc/main.m to call it, and contribute your script to the C-Menu repository so others can use it too.

![Menu, lf, Pick, and View in Action](screenshots/View_Photos.png)


See: [C-Menu Web Page](https://decision-inc.com)

---

## Preface to Installation

C-Menu is not just an application, but also an API designed for developers. Before installing C-Menu for the first time, it may be helpful to understand how C-Menu is structured and how it can be used as a development environment.

To use C-Menu as a development environment, start a new project by duplicating the C-Menu source and application directories. For example:

```bash
cp -Rpdu C-Menu C-Menu-p1
cp ~/menuapp ~/menuapp-p1
```

To use the new C-Menu-p1, change the CMENU_HOME environment variable to point to the new application directory and add ~/menuapp-p1/bin to the PATH environment variable.

```bash
export CMENU_HOME=~/menuapp-p1
PATH=~/menuapp-p1/bin:$PATH
```

Then modify the C-Menu-p1 source and/or the application files in \~/menuapp-p1 as needed per the requirements of your project.

In the C-Menu-p1 source directory, modify Prefix.mk to point to \~/menuapp-p1:

```bash
PREFIX=/home/user/menuapp-p1
```

To use C-Menu-p1, change the CMENU_HOME environment variable to point to the new application directory, ~/menuapp-p1. Then modify the C-Menu-p1 source and/or the application files in \~/menuapp-p1 per the requirements of your project. In the C-Menu-p1 source directory, modify the Makefile or CMake PREFIX to install the executables and libraries in the \~/menuapp-p1 application directory. Keep the original C-Menu source and application directories as masters for creating new projects.

Installing and accessing the C-Menu executables, libraries, and man pages from
the self-contained application directories makes it very easy to:

- manage multiple versions of C-Menu
- create discrete new projects based on the C-Menu source code
- share your C-Menu applications with others
- compare your modified version with the original

Just set your environment variables to point to the application you want, and run the executables.

## Installing the Example C-Menu Application

The C-Menu Application Directory contains user data and the C-Menu executables and libraries. The application directory is a self-contained environment that can be copied to another system and used immediately, assuming the target system has the required libraries and dependencies installed.

Install the Example C-Menu Application Directory Before building the C-Menu executables and libraries. That's important because the C-Menu executables, libraries, and man pages are installed in the self-contained application directories.

To run C-Menu, set the environment variable, CMENU_HOME, and prepend the C-Menu binary directory to your PATH environment variable. See step 2 below.

The default directory for initial installation is ~/menuapp. You can choose a different directory if you prefer. Just adjust the environment variable accordingly. See step 2 below.

Follow these steps to install the example C-Menu application directory:

1. Download the C-Menu source code from the github repository.

2. In your .bashrc or .zshrc, add the following lines to set the CMENU_HOME environment variable and prepend the C-Menu binary directory to your PATH environment variable:

```bash
export CMENU_HOME=~/menuapp
export PATH=$CMENU_HOME/bin:$PATH
```

3. Change to the C-Menu directory downloaded from github and type:

```bash
cp -Rpdu menuapp $CMENU_HOME
```

If there were no errors, you are ready to build C-Menu.

NOTE: Alternatively, there is a script, "C-Menu/install.sh" that will install the example C-Menu application directory in $CMENU_HOME. This script has not completed testing, so use it with caution for now.

## Build Requirements

- CMake 3.10 or higher, or GNU Make 4.0 or higher
- A C compiler that supports C23 (e.g., GCC or Clang)
- NCursesw v6.1 or higher, or Notcurses v3.0 or higher
- A terminal that supports 256 colors and mouse input
  Recommended: Ghostty, Kitty, or Alacritty

## To Build C-Menu

Change to the source directory, C-Menu/src, and type:

```bash
./chkbuild
```

The script should respond with a message similar to the following:

```bash
menu linked with ncurses
CMake - NCURSES
Makefile - NCURSES
CMENU_HOME=/home/user/menuapp
CMENU_SRC=/usr/local/src/C-Menu
PREFIX=/home/user/menuapp
```

The first time you run the script, or after make clean, it will return a message
saying, "menu not found - linkage check not possible". This is normal, as there
is no menu executable yet. The script will also check for the presence of the ncurses and notcurses libraries, and will report which one is being used. If both libraries are present, you can choose which one to use by running the script with the "-s" option.

If these are the options you want, proceed with the build:
To switch from NCURSES to NOTCURSES or vice versa, run the ./chkbuild script again
with the "-s" option.

```bash
./chkbuild -s
```

The script should respond with a message similar to the following:

```bash
menu linked with ncurses
CMake - NCURSES
Makefile - NCURSES
CMake switching to NOTCURSES
Makefile switching to NOTCURSES
CMENU_HOME=/home/user/menuapp
CMENU_SRC=/usr/local/src/C-Menu
PREFIX=/home/user/menuapp
```

---

To build with CMake, remain in the source directory, C-Menu/src, and type:
```bash
./cmake.sh
```
This will create a build directory if it doesn't already exist. After the
cmake.sh script finishes, change to the build directory and type:

```bash
make
make install
```

---

To build with GNU Makefile, remain in the source directory, C-Menu/src, and type:
```bash
make
make install
```

---

### Install the Example C-Menu Application







### Troubleshooting

The chkinst script checks if the cmenu executables, man pages, and libraries are correctly installed in the specified prefix directory and are the first in the PATH, MANPATH, and LIBPATH respectively.

Cd to the C-Menu/src directory and type:

```bash
./chkinst
```


You should see a list of installed files similar to the following:

```./chkinst /home/bill/menuapp
/home/bill/menuapp/bin/form ok
/home/bill/menuapp/bin/lf ok
/home/bill/menuapp/bin/menu ok
/home/bill/menuapp/bin/pick ok
/home/bill/menuapp/bin/view ok
/home/bill/menuapp/bin/rsh ok
/home/bill/menuapp/bin/rsh_static ok
/home/bill/menuapp/bin/rsh_pam ok
/home/bill/menuapp/bin/stripansi ok
/home/bill/menuapp/bin/whence ok
/home/bill/menuapp/man/man1/cmenu.1.gz ok
/home/bill/menuapp/man/man1/form.1.gz ok
/home/bill/menuapp/man/man1/lf.1.gz ok
/home/bill/menuapp/man/man1/pick.1.gz ok
/home/bill/menuapp/man/man1/rsh.1.gz ok
/home/bill/menuapp/man/man1/view.1.gz ok
/home/bill/menuapp/man/man1/whence.1.gz ok
/home/bill/menuapp/lib64/libcm.so.0.2.9 ok
cmenu installation check passed
```

If the executables are not found, check your PATH environment variable and make sure it includes the directory where the C-Menu binaries were installed. You may also find that you have multiple copies of the executables installed, and the one that is being found first in your path is not the one you just built. You can check which executable is being found by typing:

```bash
which menu
which form
which pick
which view
which lf
```

Simply remove the unneeded copies of the executables from your path, or adjust your PATH environment variable to point to the correct directory.

One particularly pervasive problem is that programs like nvim and vim may be referenced by a symbolic link, /usr/bin/view. If that link occurs before the C-Menu binary directory in your PATH, then it will obscure the C-Menu executable from the shell. You can check for this by typing:

```bash
which view
```

If this command returns /usr/bin/view, then you have that problem. You can fix it by removing the /usr/bin/view link, or preferably, by adjusting your PATH environment variable to point to the C-Menu binary directory before /usr/bin.

A good solution to this kind of issue is to prepend your C-Menu binary path,
normally ~/menuapp/bin, to your PATH environment variable. See C-Menu_bashrc.md for an example of how to do this in your .bashrc file.

Also confirm that libcm.so is in your library path as represented by /etc/ld.so.conf. Then, with root privileges, run the ldconfig command to update the shared library cache.

### Modification

The user is free to modify the source code and build their own version of
C-Menu. It is highly recommended that you use the CMake build system, as it is more flexible and easier to use than the GNU Makefile system. The CMake build system also provides better support for cross-compilation and building on different platforms.

Additionally, modification should be done in a separate branch or fork of the C-Menu source code, to avoid conflicts with the mainline development. This will also make it easier to merge changes from the mainline into your own version of C-Menu.

Valgrind and Helgrind are recommended for checking for memory leaks and threading issues. The C-Menu source code has been tested with Valgrind and Helgrind, and any issues found have been fixed. However, it is always a good idea to run these tools on your own modified version of C-Menu, to ensure that there are no new issues introduced.

## Why C-Menu?

C-Menu is built for users who want terminal applications that are:

- **Fast** - optimized C programs with a minimal footprint
- **Modular** - combine small purpose-built components into larger workflows
- **Script-friendly** - easy to integrate with shell scripts and external commands
- **Interactive** - supports keyboard and mouse driven terminal interfaces
- **Practical** - useful for both end-user tools and developer/admin utilities

Instead of treating menus, forms, selection lists, and viewers as separate one-off programs, C-Menu treats them as reusable building blocks that can be assembled into complete applications.

## Components

| Component | Purpose                                            | Typical Use                                            |
| --------- | -------------------------------------------------- | ------------------------------------------------------ |
| `menu`    | Display menus and launch actions                   | Application navigation, submenus, command dispatch     |
| `form`    | Enter, edit, validate, and process structured data | Data entry, calculations, query/update workflows       |
| `pick`    | Select one or more items from a list               | File selection, multi-select actions, command dispatch |
| `view`    | Display text and command output efficiently        | Logs, reports, source code, highlighted output         |
| `lf`      | Regular-expression-based file finder               | File discovery, filtering, pipelines                   |
| `rsh`     | Privileged shell helper                            | Controlled administrative workflows                    |
| `C-Keys`  | Keyboard and mouse diagnostic utility              | Input testing and terminal diagnostics                 |


## Quick Start

See [BUILD](docs/BUILD.md) for full build and install instructions.

A typical workflow with C-Menu looks like this:

1. Write a small menu description file
2. Launch `menu`
3. Dispatch actions to `form`, `pick`, `view`, shell commands, or other C-Menu components

Minimal example:

```text
: APPLICATIONS
:     Edit Current Project C Files
!pick -S "lf -d 5 '.*\.c$'" -T "Project Source" -c nvim %%
:     Open Root Shell
!exec rsh
```

This example shows one of C-Menu’s core ideas: the menu itself is simple, and the power comes from composing components and external commands.

## Core Concepts

C-Menu applications are usually built from plain text description files and command lines.

- **Menu** description files define choices and the commands that run when a choice is selected.
- **Form** description files define labels, input fields, and directives for processing.
- **Pick** reads items from a file or command and lets the user select one or more of them.
- **View** displays files or command output in a fast read-only interface.
- **lf** can generate file lists that feed directly into `pick`, shell pipelines, or custom scripts.

This makes C-Menu especially effective when you want to combine:

- shell commands
- external utilities
- custom scripts
- terminal UI components
- low-latency workflows

## Examples

### Menu

`menu` is the top-level dispatcher. It displays choices and runs the corresponding commands.

Example:

```bash
: APPLICATIONS
:     Full Screen Shell
!exec rsh

:     Workstation Configuration
!menu workstation_config.m

:     Diagnostic Tools
!menu diag.m
```

Use `menu` when you want:

- a text-based launcher
- a hierarchy of submenus
- a consistent front end for scripts and utilities
- a terminal-native application shell

### Form

`form` is used for entering, editing, validating, and processing structured data.

A form description file contains text lines and field definitions.

Text example:

```bash
T:5:14:Principal Amount
```

Field example:

```bash
F:5:33:14:Currency
```

Common workflow:

```bash
:     Installment Loan Calculations
!form iloan.f -i iloan.dat -S iloan -R "view -S \"amort %%\"" -o iloan.dat
```

This demonstrates a powerful pattern:

- load initial values
- process them with an external executable
- redisplay updated values
- optionally hand off results to `view`

Use `form` when you need:

- data entry
- calculations
- validation workflows
- query/update cycles
- integration with external programs

### Pick

`pick` displays a list of items and lets the user select one or more of them.

General form:

```bash
!pick [ -n maximum_number_of_selections ][ -m ] \
    [ -i input_file ][ -S executable_provider ] \
    [ -o output_file ][ -c executable %% ]
```

Example:

```bash
:     Rustlings Source
!pick -S rust_src -n 1 -T "Rustlings Source - Edit" -c nvim %%
```

You can also avoid helper scripts when a direct command is sufficient:

```bash
: Edit .c Files in Current Directory
!pick -S "lf -d 5 '.*\.c$'" -T "Project Tree - Select File to Edit" -c nvim %%
```

Use `pick` when you need:

- interactive selection from generated lists
- real-time filtering
- single- or multi-select workflows
- dispatching selected items to external commands

### View

`view` is a fast read-only viewer for files and command output.

It supports:

- Unicode
- line numbering
- regular-expression searching
- horizontal scrolling with a large virtual pad
- highlighted output from tools such as Tree-sitter, `bat`, `pygments`, and `source-highlight`

Example:

```bash
: View C-Menu Source with Tree-Sitter
!pick -S project_src -n 1 -T "Select Project Source to Highlight" -c "view -L 60 -C 85 -S \"tree-sitter highlight %%\""
```

`view` is especially useful for:

- source browsing
- log inspection
- highlighted output
- large text files
- command output that should remain read-only

### lf

`lf` is C-Menu’s regular expression file finder. The name can be read as either **list files** or **lightweight find**.

Example:

```bash
lf -d 5 -t f -a 2024-01-01 -b 2024-06-01 | xargs ls -l
```

This makes it easy to generate file sets for:

- `pick`
- shell pipelines
- batch processing
- date-based searches
- source filtering

Example integration with `pick`:

```bash
!pick -S "lf -d 5 '.*\.c$'" -T "Project Tree - Select File to Edit" -c nvim %%
```

For performance notes and additional details, see [PERFORMANCE](docs/Performance.md).

### rsh

`rsh` provides a root-shell-oriented administrative workflow intended as an alternative approach to repeatedly invoking `su` or `sudo` for certain tasks.

Example use case:

- elevate for an administrative operation
- run the required command
- exit immediately when finished

This can be useful in tightly controlled environments where short-lived privileged sessions are part of an established workflow.

## Documentation

Additional documentation is available in the `docs` directory:

- [API](docs/API.md) - developer-facing API documentation
- [CHANGELOG](docs/CHANGELOG.md) - project history and notable changes
- [USER GUIDE](docs/C-Menu-UG.md) - end-user documentation
- [AUGMENTATION](docs/extras.md) - additional examples and supporting material
- [FAQ](docs/FAQ.md) - frequently asked questions
- [INSTALLATION](docs/INSTALL.md) - build and installation instructions
- [PERFORMANCE](docs/Performance.md) - benchmarks and performance notes
- [VALGRIND](docs/valgrind.md) - memory-checking notes
- [HTML Documentation](https://decision-inc.com) - published documentation site

## Configuration

Many C-Menu options can be set either:

- on the command line, or
- in the configuration file `~/.minitrc`

Command-line options override configuration-file settings.

Examples:

```bash
# .minitrc
fill_character=_
brackets=[]
```

Configuration can be used to control display behavior and tailor the interface to your workflow.

## Platform and Requirements

C-Menu is designed for Linux and terminal-based operation.

Typical requirements:

- Linux
- a standard C library
- a terminal with the capabilities needed for the desired interface features

Optional integrations may depend on additional external tools such as:

- `nvim`
- `bat`
- Tree-sitter tools
- `source-highlight`
- `pygments`

Refer to [INSTALLATION](docs/INSTALL.md) for the exact build and runtime details.

## Security Notes

Some C-Menu components can be used in privileged or security-sensitive workflows, especially `rsh`.

Before using `rsh` or integrating C-Menu into elevated workflows, make sure you clearly define:

- who is allowed to authenticate
- how authentication is performed
- what level of privilege is granted
- what auditing or logging is required
- whether the environment is appropriate for passwordless or key-based elevation

Administrative tooling should be reviewed carefully before use in production or multi-user environments.

## Why the Design Works

C-Menu’s design is effective because it keeps the UI layer simple and composable.

Rather than forcing a single monolithic framework, it lets you connect:

- plain text configuration
- terminal-native interaction
- Unix pipelines
- external executables
- lightweight focused tools

That makes it a strong fit for:

- custom internal tools
- developer utilities
- interactive scripts
- operations workflows
- systems with limited resources

## Contributing

If you are exploring C-Menu for the first time, a good path is:

1. Read [BUILD](docs/BUILD.md)
2. Read the [USER GUIDE](docs/C-Menu-UG.md)
3. Try a small `menu` + `pick` workflow
4. Expand into `form`, `view`, and `lf` integrations

If you contribute examples, documentation improvements, or fixes, keeping examples small and practical will help new users learn the system quickly.

## See also

- [Build](docs/BUILD.md) - build instructions and requirements
- [API](docs/API.md) - developer-facing API documentation
- [CHANGELOG](docs/CHANGELOG.md) - project history and notable changes
- [User Guide](docs/C-Menu-UG.md) - end-user documentation
- [Augmentation](docs/extras.md) - additional examples and supporting material
- [FAQ](docs/FAQ.md) - frequently asked questions
- [Performance](docs/Performance.md) - benchmarks and performance notes
- [Menu](docs/menu.md) - detailed documentation for the `menu` component
- [Form](docs/form.md) - detailed documentation for the `form` component
- [Pick](docs/pick.md) - detailed documentation for the `pick` component
- [View](docs/view.md) - detailed documentation for the `view` component
- [Exercises](docs/exercises.md) - exercises to practice using C-Menu components
- [Valgrind](docs/valgrind.md) - memory-checking notes and best practices
- [Roadmap](docs/ROADMAP.md) - planned features and future directions'
- [Contributing](docs/CONTRIBUTING.md) - guidelines for contributing to the project

## Provenance

Bill Waller, the author of C-Menu, has been developing software for over 30 years. His experience includes founding a software company that built, marketed, and installed an IBM RISC/6000 based Radio / TV Station Management System for more than 500 radio and TV stations worldwide. He sold that software company to RCS in New York which later sold to iHeart Radio. Bill's lifetime dream was to build system administration and developer utilities, and In November of 2025, he started building C-Menu, and has since added the Uniform Abstrasction Layer for User Interfaces (UAL_UI) and his super fast lf file finder. Quoting Bill, "I wanted to build a toolkit that was fast, modular, and script-friendly, and that could be used to create powerful terminal-based applications without the overhead of a heavyweight GUI stack. C-Menu is the result of that vision." What drives Bill? In his words, "I want to build tools that make life easier for developers and system administrators, and that help them get their work done faster and more efficiently. C-Menu is my contribution to that goal."

## License

```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
