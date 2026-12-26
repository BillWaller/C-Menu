![C-Menu Installation](../screenshots/Installation_hdr.png)

# Installation

### Install the C-Menu Application Directory

Follow these steps to install the example C-Menu application directory:

---
1\. Download the C-Menu source code from the github repository. 

```bash
gh repo clone BillWaller/C-Menu
```

For the purpose of these instructions, we will make the following assumptions.

C-Menu distribution is installed in /usr/local/src/C-Menu
C-Menu home will be ~/menuapp
SHELL: bash
The C-Menu distribution is in its default state (NCURSES_UI is selected), and the NCursesw library is installed.

If you use different directories or a different shell, adjust the instructions accordingly. See step 3 below to switch between NCurses and Notcurses libraries.

---
2\. Add the following lines to ~/.bashrc and source it:

```bash
bill@bw1(1)~▶echo "export CMENU_HOME=~/menuapp" >> ~/.bashrc
bill@bw1(1)~▶echo "export PATH=$CMENU_HOME/bin:$PATH" ~/.bashrc
bill@bw1(1)~▶source ~/.bashrc
```

---
3\. Change to the C-Menu distribution directory and copy the menuapp directory
to your home directory:

```bash
bill@bw1(1)~▶cd /usr/local/src/C-Menu
bill@bw1(1)~▶cp -Rpdu menuapp $CMENU_HOME
```

---

### Check Build Requirements

- CMake 3.10 or higher, or GNU Make 4.0 or higher
- A C compiler that supports C23 (e.g., GCC or Clang)
- NCursesw v6.1 or higher, or Notcurses v3.0 or higher
- A terminal that supports 256 colors and mouse input
- Recommended terminals: Ghostty, Kitty, or Alacritty

---
### Prepare the Build Environment

Change to the C-Menu source directory, and verify the build type. If NCURSES_UI is selected, the ./chkbuild will respond with a message similar to the following:

```bash
bill@bw1(1)~▶cd src
bill@bw1(1)~▶./chkbuild
menu linked with ncurses
CMake - NCURSES
Makefile - NCURSES
CMENU_HOME=/home/user/menuapp
CMENU_SRC=/usr/local/src/C-Menu
PREFIX=/home/user/menuapp
```

The first time you run the script, or after make clean, it will return a message
saying, "menu not found - linkage check not possible". This is normal, as there
is no menu executable yet. The script will also check for the presence of the ncurses and notcurses libraries, and will report which one is being used.

If the NCURSES_UI is selected, and you want to build with the NOTCURSES library, run the ./chkbuild script again with the "-s" option. This toggles the build type to NOTCURSES.

```bash
bill@bw1(1)~▶./chkbuild -s
menu linked with ncurses
CMake - NCURSES
Makefile - NCURSES
CMake switching to NOTCURSES
Makefile switching to NOTCURSES
CMENU_HOME=/home/user/menuapp
CMENU_SRC=/usr/local/src/C-Menu
PREFIX=/home/user/menuapp
```

If you want to switch back to NCURSES later, run the script again with the "-s" option.

### Build and Install

---
#### CMake

Change to the C-Menu source directory:

```bash
bill@bw1(1)~▶cd /usr/local/src/C-Menu/src
```

If the C-Menu/src/build directory already exists:

```bash
bill@bw1(1)~▶rm -r build
```

Then run the cmake.sh script:

```bash
bill@bw1(1)~▶./cmake.sh
```

This will create a build directory. Change to the build directory make the
executables and C-Menu library.

```bash
bill@bw1(1)~▶cd build
bill@bw1(1)~▶make
```

When the build is complete, install.

```bash
bill@bw1(1)~▶sudo make install
```

---
#### Makefile

To build with GNU Makefile, change to the C-Menu source directory.

```bash
bill@bw1(1)~▶cd /usr/local/src/C-Menu/src
```

If C-Menu executables, C-Menu library, or *.o files already exist, remove them.

```bash
bill@bw1(1)~▶make clean
```

Make the executables and C-Menu library.

```bash
bill@bw1(1)~▶make
```

When the build is complete, install.

```bash
bill@bw1(1)~▶sudo make install
```

---
### Start C-Menu

```bash
bill@bw1(1)~▶menu
```

Enjoy your C-Menu experience!

### C-Menu Directory Structure

Because C-Menu is designed to be a framework for building applications, its
directory structure is organized to support the concept of self-contained applications. The C-Menu distribution contains an example application directory, generally installed in ~/menuapp. This directory contains everything needed to run the example C-Menu application. When the developer begins to build custom applications, the first step is to clone the example application directory and then modify it to meet the requirements of the new application. The developer can quickly switch between C-Menu applications by changing the CMENU_HOME environment variable and the PATH prefix. Because the C-Menu application directory is self-contained, it can be copied to any location on any system that supports C-Menu.

```



