![UAL_UI](../screenshots/UAL_UI_header.png)
<!-- mtoc-start -->

* [Uniform Abstraction Layer for User Interfaces (UAL_UI)](#uniform-abstraction-layer-for-user-interfaces-ual_ui)
  * [Introduction](#introduction)
  * [This Document](#this-document)
  * [How it Works](#how-it-works)
  * [UAL_UI Example 1](#ual_ui-example-1)
  * [UAL_UI Example 2](#ual_ui-example-2)
  * [Concepts](#concepts)
  * [UAL_UI Sequence of Operations](#ual_ui-sequence-of-operations)
  * [CONFIGURATION INFORMATION](#configuration-information)
    * [Init and Shared Internal Objects (SIO) Structures](#init-and-shared-internal-objects-sio-structures)
    * [Configuration File](#configuration-file)

<!-- mtoc-end -->

# Uniform Abstraction Layer for User Interfaces (UAL_UI)

## Introduction

The UAL_UI provides a Uniform Abstraction Layer that allows interactive programs to choose from multiple user interface backends without changing the program code. Currently, the UAL_UI supports NCurses and Notcurses, which are both terminal-based user interface libraries. In the future, additional backends may be added to support graphical user interfaces, such as SDL, GTK or Qt.

The UAL_UI uses NCurses-style function names, with "ui_" prepended and NCurses-style functionality while obscuring the more complicated details of the underlying implementation. This allows developers to write portable code that works in an identical manner across different user interface backends.

The UAL_UI can process ASCII text, UTF-8 encoded text, Unicode Code Points, or
ANSI SGR (Select Graphic Rendition) escape sequences, which the UAL_UI will transform into NCurses complex character strings or Notcurses extended grapheme clusters. The UAL_UI provides extremely advanced input handling capabilities, returning a data structure that contains chyron zone, surface, and window identification for mouse events, as well as character and keypress information for keyboard events.

## This Document

This document is a guide for programmers using the UAL_UI. It explains how to develop a working program with the UAL_UI and provides example code.


## How it Works

The UAL_UI provides a consistent and uniform API that allows you to write concise and compact code that works with both NCurses and Notcurses, without having to worry about the differences between the two libraries.

There is nothing to prevent you from using NCurses or Notcurses directly in your
UAL_UI programs, but doing so could break compatibility and defeat the purpose of the UAL_UI. There are exceptions, such as Notcurses multimedia functions, which are not available in NCurses. In those cases, it is recommended to segregate the multimedia functions into a separate source file.

## UAL_UI Example 1

The following snippet demonstrates how to use the UAL_UI to create a simple program that displays a message on the screen and waits for user input. The program compiles and runs with either NCurses or Notcurses with no changes to the code.

```c
// ui_hello.c
// Small program to demonstrate the UAL_UI
// Copiles and runs with either NCurses or Notcurses
// with no changes to the code and no ugly #ifdefs.

#define _GNU_SOURCE
#include "common.h"

int main(int argc, char **argv) {

    // Application Initialization
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);

    // UAL_UI Code Begins Here

    UiConfig ui_config = {.border_style = UI_BORDER_ROUNDED};
    ui_init(&ui_config, init->sio);
    ui_tracked_sfc_box(12, 50, 5, 5, "Test UI Application");
    UiSurface *sfc = ui_surface[sfc_ptr];
    ui_bkgdset(sfc, WIN, &cell_nt);
    ui_mvwaddstr(sfc, WIN, 1, 4, _("Hello!"));
    ui_mvwaddstr(sfc, WIN, 3, 4, _("Press a key or activate the mouse:"));
    ui_render();
    UiEvent ev;
    ui_get_event(sfc, WIN, NULL, &ev, -1);
    ui_shutdown();

    // UAL_UI Code Ends Here

    // Application Cleanup
    destroy_init(init);
    exit(EXIT_SUCCESS);
}
```

![UAL_UI](../screenshots/ui_hello.png)
## UAL_UI Example 2

The following snippet demonstrates how to create a simple program to display an image. The program uses capabilities not found in NCurses, so it only works with Notcurses. The program will still compile and run with NCurses, but it displays a message indicating that the image display is not supported.

If there is enough interest, the UAL_UI may be extended to support image display with NCurses in the future.

```c
// ui_visual.c
// Small program to test UI Notcurses image display
#define _GNU_SOURCE
#define _XOPEN_SOURCE 600
#include <common.h>

int main(int argc, char **argv) {
    UiMultiMedia mm;
    char image_file[256] = _("photos/mountainside_flowers.jpg");
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);
    UiConfig ui_config = {.border_style = UI_BORDER_HEAVY};
    ui_init(&ui_config, init->sio);
    ui_display_image(&mm, image_file, -1, -1, 30, 0);
    UiEvent ev;
    ui_get_event(mm.sfc, WIN, NULL, &ev, -1);
    ui_visual_destroy(&mm);
    ui_render();
    ui_shutdown();
    exit(EXIT_SUCCESS);
}
```





## Concepts

The value of the UAL_UI is that consolidates many tedious, repetitive, and error-prone tasks into uniform and easy-to-use, but powerful high-level functions.

One of the ways the UAL_UI simplifies development is with the UiSurface structure.
Instead of having to manage multiple windows, panels, pads, and planes
individually, the UAL_UI allows you to group related windows, panels, pads, and
planes together into a single surface that can be created, moved by x, y, or z axis, resized, hidden, and destroyed as a group. You can have any number of surfaces, and each surface can have any number of sub-surfaces. The key is that they aren't all in a hodge-podge, but rather organized discretely into a hierarchy of surfaces and sub-surfaces that can be manipulated as individual groups.

Take, for instance, the following display. There is a menu consisting of two
windows overlaid by a Pick foreground surface entitled, "Rustlings Source - Edit"., which is actually three windows, a box, a data window, and a split command line window.

Another surface which displays an instance of View entitled,
"rustlings/exercises/11_hashmaps/hashmap3.rs". The View popup is displayed for
the the file highlighted by the selector bar. It is a full implementation of
view, and allows the user to scroll, search, and navigate the file.

Notice the chyron zone at the bottom of the Pick surface. The developer provides
the chyron with labels and corresponding values, and the UAL_UI displays the
chyron. When the user selects one of the labels with a mouse click, the UAL_UI
automatically determines which label was selected, and returns the corresponding value to the program.

The UAL_UI also provides conveniences such as get_event(), which returns the
UiEvent structure, identifying the surface, window, and chyron zone in which the
event occurred. That information would be far more difficult to derive from NCurses or Notcurses alone. And, the programmer isn't required to do anything. The programmer doesn't even have to ask. The UAL_UI provides a UiEvent structure containing that information automatically, with every call to get_event().

![C-Menu Pick, View, and lf](../screenshots/View_Photos.png)
The above image shows two surfaces. Each has an instance of C-Menu Pick in the foreground, and a View pop-up below. The Pick surface is used to select a file, and the View surface is used to display the contents of the selected file. As the user enters additional search terms in the Pick command window, the Pick list updates to show only the files that match the additional search terms. Pressing the Enter key in the Pick window on the left will open the file in the user's editor of choice. Pressing the Enter key on a selected file in the Pick window on the right will open the image with the user's default image editor. All of these features were implemented using the UAL_UI, and the code is identical for both NCurses and Notcurses.

## UAL_UI Sequence of Operations

By following the sequence of operations below, you can create a working program with the UAL_UI.

```c
int main(int argc, char **argv) {

    // Application Initialization
 1) Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);

    // UAL_UI Code Begins Here

 2) UiConfig ui_config = {.border_style = UI_BORDER_ROUNDED};
 3) ui_init(&ui_config, init->sio);
 4) ui_tracked_sfc_box(12, 50, 5, 5, "Test UI Application");
 5) UiSurface *sfc = ui_surface[sfc_ptr];
 6) ui_bkgdset(sfc, WIN, &cell_nt);
 7) ui_mvwaddstr(sfc, WIN, 1, 4, _("Hello!"));
    ui_mvwaddstr(sfc, WIN, 3, 4, _("Press a key or activate the mouse:"));
 8) ui_render();
 9) UiEvent ev;
10) ui_get_event(sfc, WIN, NULL, &ev, -1);
11) ui_shutdown();

    // UAL_UI Code Ends Here

    // Application Cleanup
12) destroy_init(init);
```

1\. Initialize the application with new_init() and mapp_initialization() using the same arguments as provided in main, argc and argv. These functions read a user provided configuration file and populate the Init structure.

2\. Create a UiConfig structure and add any values you want to override the
   kdefault configuration.

3\. Initialize the backend library with ui_init() using the UiConfig structure.
   ui_init() will also use configuration data from mapp_initialization().


4\. Create a surface with ui_tracked_sfc_box(rows, columns, y, x, title).

5\. Create a pointer to the surface with UiSurface *sfc = ui_surface[sfc_ptr].

6\. Set the background of the surface with ui_bkgdset(sfc, WIN, &cell_nt).

7\. Add text to the surface with ui_mvwaddstr(sfc, WIN, y, x, text).

8\. Render the surface with ui_render().

9\. Create a UiEvent structure to hold event information.

10\. wait for input with ui_get_event(sfc, WIN, NULL, &ev, -1).

11\. Shutdown the backend library with ui_shutdown().

12\. Cleanup the application with destroy_init(init).

## CONFIGURATION INFORMATION

```c
    Init *init = new_init(argc, argv);
    mapp_initialization(init, argc, argv);
```

These functions are included with the UAL_UI, but are not specific to the UAL_UI. That is, they can be used in any application, regardless of whether or not it uses the UAL_UI. These functions are included in the UAL_UI to allow consolidation of the configuration structure and the code for processing it.

#### Init and Shared Internal Objects (SIO) Structures

From the perspective of the UAL_UI, the Init structure is a data structure that contains information about the application and its subordinate, the Shared Internal Objects (SIO) structure contains configuration information for the UAL_UI.


### Configuration File

A configuration file is usually located in the user's home directory. The UAL_UI
imposes no naming convention on the configuration file, but the default name is
".ualuirc". The configuration file consists of key-value pairs that specify various settings for the user application and the UAL_UI.

Each record in the configuration file consists of a label, an equal sign "=",
and a value in that order. Spaces are ignored as are comments delineated by the sequence " # ". (Notice that the "#" character preceded by a space will be recognized as a comment.)

Labels but must be unique, and should be the same as the variable names used in
the Init and SIO structures. 

You can include additional configuration files with the "include" directive. For
example, if you have a global default configuration file, you could include a
per-user configuration file that overrides the global defaults as follows:

```
include = ~/theme/default
```

Key value pairs included from configuration files are # processed in reading order as they are included. This is significant in the event that a key is included more than once in the configuration file and / or included files. Only the last value read for a key will be used by UAL_UI. If you want to override key values in the UAL_UI configuration file, you can do so by inserting an include statement for a supplemental configuration file below the keys you want to override in the UAL_UI configuration file. Conversely, if you want to use a supplemental configuration as a default that may be overridden, include it first.

Values can be enclosed in single or double quotes to preserve leading and trailing whitespace.

Values can also be specified as HTML-style hex color codes, such as #ff0000 for red. If a value is specified as a hex color code, it is parsed and stored as a hex color code in the configuration.

![Example Configuration File](../screenshots/ualuirc.png)



```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
