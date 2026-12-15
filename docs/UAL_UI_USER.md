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

1. Initialize the application with new_init() and mapp_initialization(). These functions are included with the UAL_UI, but are not specific to the UAL_UI. That is, they can be used in any application, regardless of whether or not it uses the UAL_UI. They are included in the UAL_UI code to simplify the example program by reading a user configuration file and populating the Init structure with configuration information.

Because the Init structure is used throughout the UAL_UI, it is important to understand its contents. The Init structure contains configuration information that is read from a user configuration file. The configuration file is located in the user's home directory, and is named ".ualuirc". The configuration file contains key-value pairs that specify various settings for the UAL_UI. The Init structure is populated with these settings when the application is initialized.

The map_initialization() function processes key value pairs in reading order from its main configuraiton file, ~/.ualuirc, and any other configuration files sourced with include statements such as the following:

```
include = ~/theme/default
```

Key value pairs included from configuration files are # processed in reading order as they are included. This is significant in the event that a key is included more than once in the configuration file and / or included files. Only the last value read for a key will be used by UAL_UI. If you want to override key values in the UAL_UI configuration file, you can do so by inserting an include statement for a supplemental configuration file below the keys you want to override in the UAL_UI configuration file. Conversely, if you want to use a supplemental configuration as the default, include it first.

Parsing: Lines beginning with # are comments and are ignored. Lines containing key=value pairs are parsed and the key and value are extracted. Lines without an '=' are ignored. Values are stripped of leading and trailing whitespace and quotes. Values can be enclosed in single or double quotes to preserve leading and trailing whitespace. Values can also be specified as hex color codes such as #ff0000 for red. If a value is specified as a hex color code, it is parsed and stored as a hex color code in the configuration. An unquoted '#' that is not part of a six digit hex color code and after key values have been extracted is the beginning of a comment.

![UALUIRC Configuration File](../screenshots/ualuirc.png)



```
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
```
