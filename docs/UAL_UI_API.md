![UAL_UI](../screenshots/UAL_UI.png)

# Uniform Abstraction Layer for User Interfaces (UAL_UI)

## Introduction

The UAL_UI provides a Uniform Abstraction Layer that allows interactive programs to choose from multiple user interface backends without changing the program code. Currently, the UAL_UI supports NCurses and Notcurses, which are both terminal-based user interface libraries. In the future, additional backends may be added to support graphical user interfaces, such as GTK or Qt.

The UAL_UI uses NCurses-style function names, with "ui_" prepended. The
abstraction layer provides NCurses-style functionality while obscuring the more
complicated details of the underlying implementation. This allows developers to
write portable code that works in an identical manner across different user
interface backends.

The programmer can use ASCII text, UTF-8 encoded text, Unicode Code Points, or
ANSI SGR (Select Graphic Rendition) escape sequences, which the UAL_UI will transform into NCurses complex character strings or Notcurses extended grapheme clusters. The UAL_UI provides extremely advanced input handling capabilities, returning a data structure that contains chyron zone, surface, and window identification for mouse events, as well as character and keypress information for keyboard events.

Often, the hardest part of learning NCurses, and to a greater degree Notcurses, is getting past the particular implementation details of each library. For example, Notcurses nccells are robust, but they don't support Unicode Code Points. The UAL_UI silently and automatically intercepts Unicode Code Points and encodes them as UTF-8 before handing them off to Notcurses. That's something the developer doesn't have to worry about. NCurses uses color pairs extensively, and stores colors as a closed interval \[0,1000\] while Notcurses uses a closed interval \[0,255\]. Accordingly, NCurses and Notcurses colors are not compatible and their data types aren't compatible. Notcurses uses the standard uint8_t type for color values, while NCurses uses int (32-bits). No need to worry, the UAL_UI takes care of all that for you. NCurses has functions to output strings of complex characters to the screen, but Notcurses doesn't have a function to display strings of nccells. No worries, the UAL_UI takes care of that too. We could go on all day about the intricate differences between NCurses and Notcurses, but why bother. The UAL_UI abstracts away the intricate details of each library, allowing you to create professional applications without having to learn the ins and outs of each user interface library. By providing a consistent and uniform API, the UAL_UI simplifies development and enhances code maintainability.

You may be one of the many developers who have used NCurses for years and you
have seen what Notcurses has to offer. You may have even tried to use Notcurses, but found it difficult to learn and use. The UAL_UI is designed to help you transition from NCurses to Notcurses without having to learn the intricacies of Notcurses. The UAL_UI provides a consistent and uniform API that allows you to write code that works with both NCurses and Notcurses, without having to worry about the differences between the two libraries. Just prepend "ui_" to your NCurses function calls, compile and link. Viola! You now have a program that works with both NCurses and Notcurses.

## This Document

This document is intended to be a technical reference for the UAL_UI API. Accordingly, it contains information about the internal data structures used by the UAL_UI. This is generally not information that the UAL_UI application programmer needs to know, but if you are a developer contributing to the UAL_UI, you will need to understand how the internal data structures are used.

You may also find this document useful if you are a developer who is trying to understand how the UAL_UI works, or if you are trying to debug an issue with your application that uses the UAL_UI.

In addition to information about the internal data structures used by the UAL_UI, this document contains information about the functions provided by the UAL_UI API, and the UAL_UI application developer will find it handy as a reference.

Until this document is complete, you may find it useful to refer to the UAL_UI source, which is located in the ui directory of the source tree. The UAL_UI source code contains comments that will serve as comprehensive documentation, though it may not be organized as effectively as this document. Nevertheless,  you may find it useful to read through the source code to understand how the UAL_UI works.

## How it Works

The UAL_UI provides a consistent and uniform API that allows you to write concise and compact code that works with both NCurses and Notcurses, without having to worry about the differences between the two libraries.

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

The UAL_UI also provides conveniences such as get_event(), which returns the
UiEvent structure, identifying the surface, window, and chyron zone in which the
event occurred. That information would be far more difficult to derive from NCurses or Notcurses. And, the programmer isn't required to do anything. The programmer doesn't even have to ask. The UAL_UI reports that information automatically, with every call to get_event().

And, did I mention Chyrons? 

![UiSurface](../screenshots/surface.png)

## Internal Data Structures

The UAL_UI uses separate data structures for each underlying UI library. 

NOTE: *The UAL_UI programmer should not access the members of these structures directly as that could break compatibility. Instead, the programmer should use the UAL_UI API.*

### UiCaps

```c
typedef struct {
    bool truecolor;       /**< can display 24-bit RGB colors */
    bool palette256;      /**< supports at least 256 palette entries */
    bool mouse;           /**< can deliver mouse events */
    bool unicode;         /**< handles full Unicode / UTF-8 correctly */
    bool resize;          /**< emits UIKEY_RESIZE on terminal resize */
    int color_pairs;      /**< max simultaneous color pairs; 0 = unlimited */
    bool pad_relative_yx; /**< pad coordinates relative to viewport */
} UiCaps;
```

### UiConfig

```c
typedef struct {
    UiBorderStyle border_style;
    char *log_file;       // log_file name or NULL for no logging
    UiLogLevel log_level; // log_level FATAL, ERROR, WARN, INFO, VERBOSE, DEBUG, SILENT
    bool enable_mouse;
    bool enable_alt_screen;
    bool cursor_visible;
    char tty_path[MAXLEN];
} UiConfig;
```

### UiRuntime

#### NCurses UiRuntime (Internal)

```c
struct UiRuntime {
    SCREEN *screen; // NCurses SCREEN created by newterm()
    FILE *tty_fp;   // TTY file handle opened by ui_init()
    int tty_fd;     // TTY file descriptor opened by ui_init()
    bool mouse_enabled;
    bool alt_screen;
    bool cursor_visible;
    UiBorderStyle border_style; // from UiConfig structure passed to ui_init()
    uint lines;
    uint cols;
    SIO *sio;
    PANEL *panel_main;
};
```

#### Notcurses UiRuntime (Internal)

```c
struct UiRuntime {
    struct notcurses *nc; // Notcurses context created by notcurses_init()
    FILE *tty_fp;         // TTY file handle opened by ui_init()
    int tty_fd;           // TTY file descriptor opened by ui_init()
    bool mouse_enabled;
    bool alt_screen;
    bool cursor_visible;
    UiBorderStyle border_style; // from UiConfig structure passed to ui_init()
    unsigned int lines;
    unsigned int cols;
    SIO *sio;
};
```

### UiSurfaceMeta (Internal)

UiSurfaceMeta contains metadata for a UI surface, including its position (y, x), size (lines, cols), background cell, visibility status, name, and title. This structure is used internally to store information about individual surfaces.

Notice that the only difference between the following surfaces is the data type of bkgd_cell. The UAL_UI programmer need not worry about that because the UAL_UI provides
doesn't need to worry about that because the UAL_UI provides a consistent interface for the backend UI libraries. The UAL_UI programmer uses UiCell instead of cchar_t or nccell as the data type for displayable cells.)

#### NCurses UiSurfaceMeta Structure (Internal)

```c
struct UiSurfaceMeta {
    unsigned int y;
    unsigned int x;
    unsigned int lines;
    unsigned int cols;
    cchar_t bkgd_cell;
    bool hidden;
    char name[MAXLEN];
    char title[MAXLEN];
};
```

#### NotCurses UiSurfaceMeta STructure (Internal)

```c
struct UiSurfaceMeta {
    unsigned int y;
    unsigned int x;
    unsigned int lines;
    unsigned int cols;
    struct nccell bkgd_cell;
    bool hidden;
    char name[MAXLEN];
    char title[MAXLEN];
};
```

### UiSurface (Internal)

A UiSurface is a collection of windows, panels, pads, and planes, that are generally functionally related and displayed together as a composit. It contains pointers to the associated panels and windows, a pointer to the runtime state, metadata about the surface (position, size, background cell, visibility, name, title), a pointer to the parent surface (if any), an index indicating the type of surface, and a count of sub-surfaces.

***Internally***, each UI library (such as NCurses and Notcurses), has its own specific data types. The the UAL_UI programmer should not access the members of the UiSurface structures directly, as doing so could lead to compatibility issues between the backend UI libraries. Instead, the UAL_UI should maintain compatibility with various backend UI libraries by using the UAL_UI functions provided. 

Notice that the arrays of WINDOWs and ncplanes are unionized with individual variables for each sub-surface. The variable names are obviously application specific, and the UAL_UI programmer should not use them. The UAL_UI programmer
wants to use access Instead, the UAL_UI
programmer should use the sub-surface identifiers defined in the global enum ss_t.

```c
#define INTERNAL_SUB_SURFACE_LIST(X) \
    X(BOX)                  \
    X(WIN)                  \
    X(WIN2)                 \
    X(LNNO)                 \
    X(CMDLN)                \
    X(PAD)                  \
    X(VIEWPORT)
#define AS_ENUM(NAME) NAME,
typedef enum {
    INTERNAL_SUB_SURFACE_LIST(AS_ENUM)
    USER_DEFINED_SUB_SURFACE_LIST(AS_ENUM)
    SUB_SFC_MAX
} ss_t;
#define AS_STRINGS(NAME) #NAME,
static const char *ss_n[] = {
    INTERNAL_SUB_SURFACE_LIST(AS_STRINGS)
    USER_DEFINED_SUB_SURFACE_LIST(AS_STRINGS)};

// The UAL_UI application programmer should not change these definitions.
```

directly, but instead, use the UAL_UI API.
A UAL_UI programmer may use sub-surfaces S[1-6] as defined in the USER_DEFINED_SUB_SURFACES_LIST macro in ui/ui_user_defined.h. The UAL_UI
programmer may also edit the USER_DEFINED_SUB_SURFACE_LIST macro to define their
own sub_surface identifiers. The identifiers must be unique within the list, and must not conflict with the existing SUB_SURFACE_LIST identifiers, BOX, WIN, WIN2, LNNO, CMDLN, PAD, and VIEWPORT. SUB_SFC_MAX is automatically updated to reflect the total number of sub-surfaces, including user-defined sub-surfaces.

```c
// ui_user_defined.h
//
/*╭──────────────────────────────────────────────────────────────╮
  │ USER_DEFINED_SUB_SURFACE_LIST                                │
  ╰──────────────────────────────────────────────────────────────╯*/
#ifndef USER_DEFINED_SUB_SURFACE_LIST_H
#define USER_DEFINED_SUB_SURFACE_LIST_H
#define USER_DEFINED_SUB_SURFACE_LIST(X) \
    X(S1)        \
    X(S2)        \
    X(S3)        \
    X(S4)        \
    X(S5)        \
    X(S6)
#endif
```

The example USER_DEFINED_SUB_SURFACE_LIST above contains surfaces S[1-6] as placeholder examples. They may be left in place or replaced, or the entire list S[1-6] may be deleted and replaced with your own sub-surface identifiers.

The UAL_UI, C-Menu, and View use INTERNAL_SUB_SURFACE_LIST, pre-defined sub-surface identifiers, BOX, WIN, WIN2, LNNO, CMDLN, and VIEWPORT, internally, and this list must not be disturbed. The UAL_UI programmer may use the sub-surfaces listed in INTERNAL_SUB_SURFACE_LIST and those defined in USER_DEFINED_SUB_SURFACE_LIST.

For example:

```c
// ui_user_defined.h
//
/*╭──────────────────────────────────────────────────────────────╮
  │ USER_DEFINED_SUB_SURFACE_LIST                                │
  ╰──────────────────────────────────────────────────────────────╯*/
#ifndef USER_DEFINED_SUB_SURFACE_LIST_H
#define USER_DEFINED_SUB_SURFACE_LIST_H
#define USER_DEFINED_SUB_SURFACE_LIST(X) \
    X(MY_APPLICTION_WINDOW)
#endif
```

#### NCurses UiSurface Structure (Internal)

```c
struct UiSurface {
    union {
        struct {    // DEPRECATED - will be removed
                    // replaced with sub-surface identifier enums
            PANEL *box_pan;
            PANEL *win_pan;
            PANEL *win2_pan;
            PANEL *lnno_pan;
            PANEL *cmdln_pan;
            PANEL *pad_pan;
            PANEL *viewport_pan;
            PANEL *plane2_pan;
        }; // END DEPRECATION
        struct {
            PANEL *mpan[SUB_SFC_MAX];
        };
    };
    union {
        struct {    // DEPRECATED - will probably be removed
                    // replaced with sub-surface identifier enums
            WINDOW *box;
            WINDOW *win;
            WINDOW *win2;
            WINDOW *lnno;
            WINDOW *cmdln;
            WINDOW *pad;
            WINDOW *viewport;
            WINDOW *plane2;
        }; // END DEPRECATION
        struct {
            WINDOW *mwin[SUB_SFC_MAX];
        };
    };
    struct UiRuntime *runtime;
    struct UiSurfaceMeta meta[SUB_SFC_MAX];
    struct UiSurface *parent;
    int sfc_idx;
    int sub_cnt;
};
```

#### Notcurses UiSurface Structure (Internal)

NOTE: The Notcurses UiSurface structure is similar to the NCurses UiSurface structure, but it uses ncplane pointers instead of WINDOW pointers. 

```
According to the Notcurses documentation: An ncplane corresponds loosely to an NCURSES Panel, but is the primary display surface of notcurses—there is no object corresponding to a bare NCURSES WINDOW. 
```

With the UAL_UI, you need not worry about the differences between the NCurses and Notcurses UiSurface structures. The UAL_UI provides a consistent interface for both backend UI libraries, so you can use the same functions and data types regardless of which library you are using.

```c
struct UiSurface {
    union {
        struct {    // DEPRECATED - will probably be removed
                    // replaced with sub-surface identifier enums
            struct ncplane *box;
            struct ncplane *win;
            struct ncplane *win2;
            struct ncplane *lnno;
            struct ncplane *cmdln;
            struct ncplane *pad;
            struct ncplane *viewport;
            struct ncplane *plane2;
        }; // END DEPRECATION
        struct {
            struct ncplane *mplane[SUB_SFC_MAX];
        };
    };
    struct UiRuntime *runtime;
    struct UiSurfaceMeta meta[SUB_SFC_MAX];
    struct UiSurface *parent;
    int sfc_idx;
    int sub_cnt;
};
```

### UiChyron

The UiChyron is simply a string of text that is displayed in a surface window. It can be used to display messages, prompts, or other information to the user. The UiChyron structure contains an array of key bindings, a string for displaying messages, a buffer for wide character strings, a length for the chyron string, a pointer to the surface for the chyron, and coordinates for displaying the chyron in the window.

If a pointer to the UiChyron structure is passed to ui_get_event(), the UAL_UI
will automatically determine a keycode to return based on the position of the
mouse click. It is up to the application code to act on the keycode returned by
ui_get_event().

#### UiChyronKey Structure (Internal)

```c
typedef struct {
    bool active;                  /**< whether the key binding is active */
    char text[CHYRON_KEY_MAXLEN]; /**< command text associated with the key code */
    uint keycode;                 /**< key code associated with the command */
    uint end_pos;                 /**< end position of the command text */
    UiCell cell_base;             /**< cell base for colors/attributes */
} UiChyronKey;
```

#### UiChyron Structure (Internal)

```c
typedef struct {
    UiChyronKey *key[CHYRON_KEYS]; /**< array of key bindings for the chyron */
    char s[MAXLEN];                /**< the chyron string, for displaying messages in */
    UiCell cmplx_buf[MAXLEN];      /**< the chyron wide character string */
    uint l;                        /**< length of the chyron string, for display */
    struct UiSurface *sfc;         /** pointer to surface for the chyron */
    ss_t w;                        /** index to window of surface */
    uint y;                        /** y coordinante of the chyron in the window */
} UiChyron;
```

## UiCell Structure (Internal)

The following structures define the UiCell data type, which is a typedef for cchar_t in NCurses and nccell in Notcurses. The UiCell structure contains a union of different representations of a character, including a Unicode code point, an extended grapheme cluster, and an array of bytes. It also contains attributes and color information for the character.

NOTE: The Notcurses UiCell represents only part of the nccell structure. For
multi-byte sequences longer than 4 bytes Notcurses stores the additional bytes
into a linked memory pool of extensions. This linkage is established by the gcluster_backstop member of the UiCell structure. The UAL_UI programmer need not worry about this, as the UAL_UI provides a consistent interface for both backend UI libraries.

### NCurses UiCell Structure (Internal)

```c
struct UiCell {
    uint32_t cc;
    attr_t attrs;
    uint16_t pair;
};
```

### Notcurses UiCell Structure (Internal)

```c
struct UiCell {
    union {
        uint32_t gcluster;
        uint8_t u8[4];
        char c[4];
    };
    char gcluster_backstop;
    uint8_t width;
    uint16_t stylemask;
    uint32_t chhannels;
    union {
        struct {
            union {
                struct {
                    uint8_t b_b, b_g, b_r, b_a;
                };
                uint32_t bargb;
            };
            union {
                struct {
                    uint8_t f_b, f_g, f_r, f_a;
                };
                uint32_t fargb;
            };
        };
        uint64_t channels;
    };
};
```

---

## Displayable Data Types

```
    char  ascii character
  char *  ascii string
   mbstr  multi-byte string
 wchar_t  wide character
     UCP  Unicode code point
  UiCell  cchar_t NCurses complex character
  UiCell  Notcurses nccell
gcluster  extended grapheme cluster
ANSI SGR  ANSI SGR escape sequence
```

## Display Functions

### UI Display Functions - Taxonomy

We decided to use the NCurses naming convention for the UAL_UI display functions
because it is widely known and used by developers and the taxonomy of NCurses
display functions is easy to understood and remember.

The NCurses library provides a some display functions that are not available in Notcurses, such as ui_add_wchstr() and ui_mvwadd_wchnstr(). These are useful functionss, so we have included them in the UAL_UI.

#### UI Display Functions Naming Convention

```
Examples:

    mvwaddch()
          ch   character to add

    mvwaddnstr()
          n...   at most n characters
           str   string
```

#### Decoding and Encoding UI Display Function Names

```
    mvwadd_wchnstr()
    mv.... .......   move the cursor to the specified position before display
    ..w... .......   destination window or plane
    ...add .......   action
    ...... wch....   wide character cchar_t
    ...... ...n...   at most n characters
    ...... ....str   string
```

#### Parameterization of UI Display Functions

Generally, the UAL_UI display functions take the following parameters:

```
       s (UiSurface *) surfaceto display on.
       w (ss_t) sub-surface identifier to display on.
       y (uint) vertical line or row
       x (uint) horizontal position or column
       c (char) character
      wc (wchar_t *) wide character
    text (char *)string
  UiCell (cchar_t *) NCurses complex character
  UiCell (NcCell *) NotCurses NcCell
       n (int) number of characters (space fill if necessary)
       m (int) at most characters (truncate if necessary)
```

## UI Display Functions

### UI_WCLRTOBOT

```c
int ui_wclrtobot(UiSurface *s, ss_t w) 
```

```
Clear to the bottom of the window in a surface window

s - surface to modify
w - window index within the surface

Return 0 on success, -1 on error
```

### UI_WCLRTOEOL

```c
int ui_wclrtoeol(UiSurface *s, ss_t w)
```

```
Clear to the end of the line in a surface window

s - surface to modify.
w - window index within the surface.

Return 0 on success, -1 on erro.
```

---

## Text Character Display Function (char)

### UI_DISPLAY_CH_YX (char)

```c
int ui_display_ch_yx(UiSurface *s, ss_t w, uint y, uint x, const char c) 
```

```
Display a character at a specific position in a surface window

s - surface to modify
w - window index within the surface
y - y-coordinate (row) to display the character
x - x-coordinate (column) to display the character
c - character to display

Rreturn 0 on success, -1 on error
```

---

## Text String Display Functions (char *)

### UI_DISPLAY_TEXT (char *)

```c
int ui_display_text(UiSurface *s, ss_t w, uint y, uint x, const char *text) 
```

```
Display a text string in a surface window

   s - surface to modify
   w - window index within the surface
text - text string to display

Return 0 on success, -1 on err
```

### UI_DISPLAY_TEXT_N (char *)

```c
int ui_display_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n) 
```

```
Display a text string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the text
   x - x-coordinate (column) to display the text
text - text string to display

Return 0 on success, -1 on error
```

### UI_DISPLAY_TEXT (char *)

```c
Display a text string at a specific position in a surface window,
filling the remaining space with spaces if the string is shorter than m

  s - surface to modify
  w - window index within the surface
  y - y-coordinate (row) to display the text
  x - x-coordinate (column) to display the text
  str - text string to display
m number of characters to display, padding with spaces if necessary

 0 on success, -1 on error
```

### UI_DISPLAY_TEXT_FILL (char *)

```c
int ui_display_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)
```

```
Display a text string at a specific position in a surface window, filling the remaining space with spaces if the string is shorter than n

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the text
   x - x-coordinate (column) to display the text
text - text string to display
   n - number of characters to display, padding with spaces if necessary

Return 0 on success, -1 on error
```

```c
int ui_display(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)
```

```
Display a text string at a specific position in a surface window, filling the remaining space with spaces if the string is shorter than n

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the text
   x - x-coordinate (column) to display the text
text - text string to display
   n - number of characters to display, padding with spaces if necessary

Return 0 on success, -1 on error
```

## Character Display Function

### UI_MVWADDCH (char)

```c
int ui_mvwaddch(UiSurface *s, ss_t w, uint y, uint x, const char c)
```

```
Display a character in a surface window

s - surface to modify
w - window index within the surface
c - character to display

Return 0 on success, -1 on error
```

---

## ASCII Text Display Functions

### UI_WADDSTR (char *)

```c
int ui_waddstr(UiSurface *s, ss_t w, const char *text) {
```

```
Display a text string in a surface window

   s - surface to modify
   w - window index within the surface
text - text string to display

Return 0 on success, -1 on error
```

### UI_WADDNSTR (char *)

```c
int ui_waddnstr(UiSurface *s, ss_t w, const char *text, int m)
```

```
Display a text string in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
text - text string to display
   m - maximum number of characters to display from the text string

Return 0 on success, -1 on error
```

### UI_MVWADDSTR (char *) 

```c
int ui_mvwaddstr(UiSurface *s, ss_t w, uint y, uint x, const char *text) 
```

```
Display a text string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the text
   x - x-coordinate (column) to display the text
text - text string to display

Return 0 on success, -1 on error
```

### UI_MVWNADDSTR (char *)

```c
int ui_mvwaddnstr(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)
```

```
Display a text string at a specific position in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the text
   x - x-coordinate (column) to display the text
text - text string to display
   m - maximum number of characters to display from the text string

Return 0 on success, -1 on error
```

### UI_MVWADDSTR_FILL (char *)

```c
int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *str, int m)

```c
int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *str, int m)
```

```
Display a text string at a specific position in a surface window, filling the remaining space with spaces if the string is shorter than m

  s - surface to modify
  w - window index within the surface
  y - y-coordinate (row) to display the text
  x - x-coordinate (column) to display the text
str - text string to display
  m - number of characters to display, padding with spaces if necessary

Return 0 on success, -1 on error
```

---

## Wide Character Display Functions (wchar_t *)

### UI_WADDWSTR (wchar_t *)

```c
int ui_waddwstr(UiSurface *s, ss_t w, const wchar_t *wstr)
```

```
Display a wide-character string in a surface window

   s - surface to modify
   w - window index within the surface
wstr - wide-character string to display

Return 0 on success, -1 on error
```

### UI_MVWADDWSTR (wchar_t *)

```c
int ui_mvwaddwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr) 
```

```
Display a wide-character string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the wide-character string
   x - x-coordinate (column) to display the wide-character string
wstr - wide-character string to display

Return 0 on success, -1 on error
```

### UI_WADDNWSTR (wchar_t *)

```c
int ui_waddnwstr(UiSurface *s, ss_t w, const wchar_t *wstr, int m)
```

```
Display a wide-character string in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
wstr - wide-character string to display
   m - maximum number of wide characters to display from the wide-character string

Return 0 on success, -1 on error
```

### UI_MVWADDNWSTR (wchar_t *)

```c
int ui_mvwaddnwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr, int m)
```

```
Display a wide-character string at a specific position in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the wide-character string
   x - x-coordinate (column) to display the wide-character string
wstr wide-character string to display
   m - maximum number of wide characters to display from the wide-character string

Return 0 on success, -1 on error
```

---

## UiCell Display Functions (UiCell *)

### UI_WADD_WCH (UiCell *)

```c
int ui_wadd_wch(UiSurface *s, ss_t w, const UiCell *cell) 
```

```
Display a complex character in a surface window

   s - surface to modify
   w - window index within the surface
cell - complex character (UiCell) to display

Return 0 on success, -1 on error
```

### UI_MVWADD_WCH (UiCell *)

```c
int ui_mvwadd_wch(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)
```

```
Display a complex character at a specific position in a surface window.

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to display the complex character
   x - x-coordinate (column) to display the complex character
cell - complex character (UiCell) to display

Return 0 on success, -1 on error
```


### UI_WADD_WCHNSTR (UiCell *)

```c
int ui_mvwadd_wchnstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell, uint m)
```

```
Display a complex character string in a surface window, with a maximum length

        s - surface to modify
        w - window index within the surface
cmplx_buf - complex character string (array of UiCell) to display
        n - maximum number of complex characters to display from the complex character string

Rreturn 0 on success, -1 on error
```

### UI_MVWADD_WCHSTR (UiCell *)

```c
int ui_mvwadd_wchstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)
```

```
Display a complex character string at a specific position in a surface window
        s - surface to modify
        w - window index within the surface
        y - y-coordinate (row) to display the complex character string
        x - x-coordinate (column) to display the complex character string
cmplx_buf - complex character string (array of UiCell) to display

Return 0 on success, -1 on error
```

---

## Chyron Functions

The chyron is a string of text that is displayed on a line in a surface window. The string is composed of labels, associated with key codes. In ui_get_event(), mouse clicks are translated into key codes based on the position of the click relative to the labels in the chyron string. The key codes are returned to the application, which can then take appropriate action.

The chyron is a convenient way to provide mouse click functionality. Just give the chyron a list of labels and corresponding key codes, and the UAL_UI will take care of the rest.

### UI_ACTIVATE_ALL_CHYRON_KEYS

```c
void ui_activate_all_chyron_keys(UiChyron *chyron)
```

```
Activate all keys in the chyron structure

chyron - name of the chyron structure
```

### UI_ACTIVATE_CHYRON_KEY

```c
void ui_activate_chyron_key(UiChyron *chyron, uint k)
```

```
Activate a single key in the chyron structure

chyron - name of the chyron structure
     k - chyron key to activate
```

### UI_ASSIGN_CHYRON_WIN

```c
int ui_assign_chyron_win(UiChyron *chyron, UiSurface *sfc, ss_t w, char *y)
```

```
Assign surface and window to chyron structure
    chyron - pointer to UiChyron structure
       sfc - pointer to UiSurface structure
       win - window index (WIN or BOX)
         y - line number for chyron display

Returns 0 on success, -1 on error

Assigns the specified surface and window to the chyron structure. It also sets the line number for displaying the chyron. If the input string y is "-", it sets the line number to the last line of the surface. Otherwise, it converts the string y to an integer and sets it as the line number, ensuring it does not exceed the maximum line number of the surface.
```

### UI_COMPILE_CHYRON

```c
void ui_compile_chyron(UiChyron *chyron)
```

```
Construct the chyron string from the chyron structure

chyron - the UiChyron structure to compile

The chyron string is constructed by concatenating the labels of the set keys, separated by _(" | "). The end_pos values for each key are set to determine the zones for mouse clicks. When a mouse click occurs, the get_chyron_key function uses the end_pos values to determine which key was clicked based on the X position of the click.
```

### UI_DEACTIVATE_ALL_CHYRON_KEYS

```c
void ui_deactivate_all_chyron_keys(UiChyron *chyron)
```

```
Deactivate all keys in the chyron structure

chyron - pointer to the chyron structure
```

### UI_DEACTIVATE_CHYRON_KEY

```c
void ui_deactivate_chyron_key(UiChyron *chyron, uint k)
```

```
Deactivate chyron key
chyron - pointer to chyron structure
     k - chyron_key index
```

### UI_DESTROY_CHYRON

```c
UiChyron *ui_destroy_chyron(UiChyron *chyron)
```

```
Destroy the chyron structure

chyron - pointer to chyron structure

Return nullptr
```

### UI_DISPLAY_CHYRON

```c
void ui_display_chyron(UiSurface *sfc, ss_t w, UiChyron *chyron, uint line, uint col)
```

```
Display chyron on the specified line and column of the surface

   sfc - Pointer to the UiSurface structure
     w - Window index (ex. WIN or BOX)
chyron - Pointer to the UiChyron structure
  line - Line number where the chyron should be displayed
   col - Column number where the chyron should start

This function displays the compiled chyron string on the specified line and column of the given surface. It first moves the cursor to the specified position, clears to the end of the line, and then writes the chyron string. Finally, it moves the cursor back to the specified column for user input.
```

### UI_GET_CHYRON_KEY

```c
int ui_get_chyron_key(UiChyron *chyron, uint x)
```

```
Get chyron keycode from mouse click

chyron - pointer to chyron structure
     x - mouse X position

Return Keycode

This function is called by ui_get_event() to translate mouse click positions
into key codes.
```


### UI_IS_SET_CHYRON_KEY

```c
bool ui_is_set_chyron_key(UiChyron *chyron, uint k)
```

```
Check if a chyron key label is set

chyron - structure
     k - function key index (0-19)

Return true if set, false if not set
```

### UI_NEW_CHYRON

```c
UiChyron *ui_new_chyron(UiSurface *sfc, ss_t w)
```

```
Create new chyron structure

Return pointer to new chyron structure

This function allocates memory for a new chyron structure and its associated keys. It initializes the structure to zero and returns a pointer to the newly created chyron. If memory allocation fails, it calls ui_abend() to terminate the program with an error message.
```

### UI_SET_CHYRON_KEY

```c
void ui_set_chyron_key(UiChyron *chyron, uint k, char *s, uint kc)
```

```
Set chyron key using default color pair (cp_nt_rev)

chyron - pointer to chyron structure
     k - chyron key index (0-19)
     s - chyron key label
    kc - chyron key code

This function sets the label and keycode for a function key in the chyron structure. It uses the default color pair cp_nt_rev for the key label. If the input string s is not empty, it copies the string into the chyron key's text field. If the input string is empty, it sets the first character of the text field to '\0' to indicate that the key is not set. The keycode is stored in the chyron key's keycode field, and the color pair index is set to cp_nt_rev.
```

### UI_SET_CHYRON_KEY_CB

```c
void ui_set_chyron_key_cb(UiChyron *chyron, uint k, char *s, uint kc, UiCell cell_base)
```

```
Set chyron key with color pair (cp)

   chyron - pointer to chyron structure
        k - chyron key index (0-19)
        s - chyron key label
       kc - chyron key code
cell_base - color pair for chyron key label

This function is like set_chyron_key, except it includes a color pair
```

### UI_UNSET_CHYRON_KEY

```c
void ui_unset_chyron_key(UiChyron *chyron, uint k)
```

```
Unset a chyron key label

chyron - pointer to chyron structure
     k - chyron key index
```

---

## Miscellaneous Functions

### UI_ABEND

```c
void ui_abend(int ec, char *s)
```

```
Abnormal termination of the program.

ec - error code to pass to exit()
 s - string containing an error message

This function is called when a fatal error occurs.
It prints an error message to the standard error stream, does what it can to clean-up terminal IO states, and exits the program as gracefully as possible with the specified exit code.
```

### UI_ACTION_DISPOSITION

```c
bool ui_action_disposition(char *title, char *action_str)
```

```
Notifies the user of how an action was disposed.

     title - displayed on the top line of the window, interrupting the top border.
action_str - what happened, for example: "Download complete", or "Network Connection Failed"
```
### UI_ANSWER_YN

```c
int ui_answer_yn(char *msg0, char *msg1, char *msg2, char *msg3)
```

```
Prompt the user for a Yes or No answer.

msg[0-3] - message string to display in the dialog window.
```

### UI_APPLY_GAMMA

```c
void ui_apply_gamma(RGB *rgb)
```

```
Applies gamma correction to the RGB color specified.

rgb - pointer to the RGB color structure

If the color components, red, green, and blue are equal, the GRAY_GAMMA number is applied to all three. Otherwise, the individual gamma numbers, RED_GAMMA, GREEN_GAMMA, and BLUE_GAMMA, stored in the rgb struct, are applied to red, green, and blue components respectively.
```

### UI_BORDER_DISPLAY

```c
int ui_border_display(UiSurface *sfc)
```

```
Display a border around the specified window

    sfc - pointer to the UiSurface structure
      w - window identity within the surface

Displays a border around the specified window using the box characters specified in the system internal objects structure, SIO, during UAL_UI initialization.

The border styles are defined in the global enum, UiBorderStyle.

     UI_BORDER_SINGLE L"─│├┤┬┴┼┌┐└┘"
     UI_BORDER_DOUBLE L"═║╠╣╦╩╬╔╗╚╝";
    UI_BORDER_ROUNDED L"─│├┤┬┴┼╭╮╰╯";
      UI_BORDER_HEAVY L"━┃┣┫┳┻╋┏┓┗┛";
       UI_BORDER_NONE L"           ";

If the lines above do not display correctly in your web browser, please refer to the
image below:
```

![UI_BORDER](../screenshots/ui_border.png)

### UI_BORDER_TITLE

```c
int ui_border_title(UiSurface *sfc, const char *title)
```

```
Display a box with a title around the specified window

  box - Pointer to the window to display the box around
title - Title text to display at the top of the box

This function is similar to border_display(), but it also includes a title at the top of the box. The title is displayed in the center of the top edge of the box, and the horizontal line is displayed on either side of the title. Use this function when you want to display a title.
```

### UI_BORDER_YSPLIT

```c
int ui_border_ysplit(UiSurface *sfc, uint y)
```

```
Display a box with a separator line around the specified window

box - Pointer to the window to display the box around
  y - Line number where the separator line should be displayed

This function displays a box around the specified window, similar to border_display(), but it also includes a horizontal separator line that divides the box into two sections. The separator line is displayed at a fixed position (line 00, page 00) and extends across the width of the box. Use this function when you want to visually separate two sections within a window, such as for a header and content area.
```

### UI_BORDER_YSPLIT_TEXT

```c
int ui_border_ysplit_text(UiSurface *sfc, char *text, uint separator_line)
```

```
Display a box with a separator line and text around the specified window

           box - Pointer to the window to display the box around
          text - Text to display in the middle of the separator line
separator_line - Line number where the separator line should be displayed

This function displays a box around the specified window, similar to border_display(), but it also includes a horizontal separator line that divides the box into two sections. The separator line is displayed at the specified line number and extends across the width of the box, with the provided text displayed in the middle of the line. Use this function when you want to visually separate two sections within a window and label the separator with descriptive text.
```

### UI_CM_SURFACE_DESTROY

```c
int ui_cm_surface_destroy(UiSurface *sfc)
```

```
Destroy the most recently created surface

Rreturn 0 on success, -1 if no surfaces exist

This function destroys the most recently created surface and decrements the surface pointer. It should be called when a surface is no longer needed to free up resources. If there are no surfaces to destroy, it returns -1. @note The difference between this function and ui_surface_destroy() is that this function destroys the surface pointed to by the surface pointer (sfc_ptr) and decrements the surface pointer after destroying the surface.
```

### UI_DISPLAY_ERROR

```c
int ui_display_error(char *msg0, char *msg1, char *msg2, char *msg3)
```

```
Display an error message window or print to stderr

msg0 - first error message line
msg1 - second error message line
msg2 - third error message line
msg3 - fourth error message line

Return Key code of user command
```

### UI_DESTROY_CURSES

```c
void ui_destroy_curses()
```

```
Destroy the curses UI and restore the terminal to its original state.

This function checks if either ncurses or notcurses is open. If so, it shuts down the UI, restores the terminal settings, and resets signal handling to default.
```


### UI_INIT_CLR_PALETTE

```c
bool ui_init_clr_palette(SIO *sio)
```

```
 Initialize the color palette for the UI

sio - pointer to the SIO structure containing color settings

Return true on success, false on failure

This function initializes the color palette for the UI by setting up standard colors and their corresponding RGB values. It uses the ui_chg_color function to set each color in the SIO structure. The function returns true if all colors are successfully initialized, and false if any errors occur during the process.

```

### UI_INITIALIZE_SIO

```c
void ui_initialize_sio(SIO *sio)
```

```
Initialize the SIO structure and set up color pairs and UiCells

sio - pointer to the SIO structure containing color settings

The Shared Internal Objects (SIO) structure is a global structure that holds
various objects and settings used throughout the UAL_UI library.

This function initializes the SIO structure, sets up gamma correction values,
initializes the color palette, and creates standardized color pairs and UiCells for
various UI elements. It ensures that the UI is ready for rendering with the specified
color settings.
```

### UI_ISO8601_TIMESTAMP

```c
char *ui_iso8601_timestamp(char *buf, size_t n, bool local)
```

```
Generate an ISO 8601 timestamp string

  buf - buffer to store the timestamp string
    n - size of the buffer
local - true to use local time or false for UTC

Return Pointer to the buffer containing the timestamp string */
```

### UI_MBC_TO_WC

```c
void ui_mbc_to_wc(wchar_t wc[2], const char mbc)
```

```
Convert a multibyte character to a wide character

 wc - output array for wide characters (size 2)
mbc - input multibyte character

This function converts a single multibyte character to a wide character. It uses the mbrtowc function to perform the conversion and handles any errors by setting the output to a question mark ('?') if the conversion fails. The output array is null-terminated.
```


### UI_MBSTR_TO_CELLSTR

```c
uint ui_mbstr_to_cellstr(UiSurface *sfc, ss_t w, UiCell *cmplx_buf, const char *str, 
                         const UiCell *cell_base, uint *p, const uint atmost)
```

```
Convert a multibyte string to an array of UiCell structures

cmplx_buf - pointer to an array of UiCell structures where the converted characters 
            will be stored
      str - pointer to the multibyte string to be converted
cell_base - pointer to a UiCell structure that serves as the base for attributes and
            color pair
        p - pointer to a uint variable that will hold the number of converted 
            characters If NULL, a local variable is used.
   atmost - maximum number of characters to convert (including the null terminator)

Return The number of converted characters (excluding the null terminator)
```


### UI_MBSTR_TO_WCSTR

```c
wchar_t *ui_mbstr_to_wcstr(const char *mb_str)
```

```
Convert a multibyte string to a wide character string
mb_str - multibyte string to convert

Return Pointer to the newly allocated wide character string, or nullptr on error

This function converts a null-terminated multibyte string to a wide character string. It first calculates the required length for the wide character string, allocates memory for it, and then performs the conversion. The caller is responsible for freeing the allocated memory. If an error occurs during conversion, the function returns nullptr.
```

### UI_OPEN_LOG

```c
FILE *ui_open_log()
```

```
Open the log file for writing
Return FILE pointer to the opened log file
```

### UI_PARSE_ANSI

```c
void ui_parse_ansi(char *ansi_str, attr_t *attr, uint *cpx)
```

```
Parse ANSI escape sequences for color and attributes

ansi_str - ANSI escape sequence string
    attr - pointer to attribute variable to be updated
     cpx - pointer to color pair index to be updated

This function parses an ANSI escape sequence string (e.g., _("\033[31;1m")) and updates the provided attribute and color pair index accordingly. It handles standard colors, extended colors, and text attributes like bold, underline, etc.
```

### UI_PERROR

```c
int ui_perror(char *emsg_str)
```

```
Display a simple error message window or print to stderr
emsg_str - error message string

Return Key code of user command
```

### UI_PREFRESH

```c
int ui_prefresh(UiSurface *s, ss_t w, int pminrow, int pmincol, int sminrow, int smincol, int smaxrow, int smaxcol) 
```

```
Refresh a specific window within a UiSurface, updating the display
      s - pointer to the UiSurface containing the window to be refreshed
      w - index of the window within the surface to be refreshed
pminrow - minimum row of the pad to be displayed
pmincol - minimum column of the pad to be displayed
sminrow - minimum row of the screen where the pad will be displayed
smincol - minimum column of the screen where the pad will be displayed
smaxrow - maximum row of the screen where the pad will be displayed
smaxcol - maximum column of the screen where the pad will be displayed

Return 0 on success, or -1 on failure
```

NOTE: The UAL_UI  creates the equivalent of an NCurses PAD with ui_surface_addpad(), and this function works exactly like NCurses prefresh. 

### UI_RGB_TO_XTERM256_IDX

```c
uint ui_rgb_to_xterm256_idx(RGB *rgb)
```

```
Convert RGB color to XTerm 256 color index
rgb - RGB color structure containing red, green, and blue components

Return XTerm 256 color index

This function converts an RGB color to the nearest XTerm 256 color index. It first checks if the color is a shade of gray, and if so, it uses the gray ramp. Otherwise, it calculates the nearest color in the 6x6x6 color cube.
```

### UI_SURFACE_ADDPAD

```c
int ui_surface_addpad(UiSurface *s, ss_t pad, ss_t p, uint lines, uint cols, uint begy, uint begx, bool hidden)
```

```
Add a new pad to the specified UiSurface

       s - pointer to the UiSurface to which the pad will be added
       w - index of the window within the surface where the pad will be created
view_win - index of the window that will be used to view the pad
   lines - number of lines (rows) for the new pad
    cols - number of columns for the new pad
    begy - y-coordinate (row) for the new pad's position (ignored in this
           implementation)
    begx - x-coordinate (column) for the new pad's position (ignored in this
           implementation)

Return 0 on success, or -1 on failure
```

### UI_SURFACE_ADDWIN

```c
int ui_surface_addwin(UiSurface *s, ss_t w, ss_t p, uint lines, uint cols, uint y, uint x)
```

```
Add a new window to the specified UiSurface

    s - pointer to the UiSurface to which the window will be added
    w - index of the window within the surface where the new window will be created
    p - index of the parent window from which the new window will be derived
        lines number of lines (rows) for the new window
 cols - number of columns for the new window
    y - y-coordinate (row) for the new window's position relative to the parent
        window
    x - x-coordinate (column) for the new window's position relative to the parent
        window

Return 0 on success, or -1 on failure
```

### UI_SURFACE_BOX

```c
int ui_surface_box(UiSurface *parent, ss_t p, uint lines, uint cols, uint y, uint x, const char *wtitle) 
```

```
Create a new UI surface with a border box and optional title
parent - pointer to the parent UiSurface, or NULL for a top-level surface
     p - index of the parent window to derive from, if applicable
 lines - number of lines (rows) for the new surface
  cols - number of columns for the new surface
     y - y-coordinate (row) for the new surface's position
     x - x-coordinate (column) for the new surface's position
wtitle - title string to display in the border box, or NULL for no title

Return A pointer to the newly created UiSurface with a border box, or NULL on failure.
```

### UI_SUB_SURFACE_STR

```c
const char *ui_sub_surface_str(ss_t w)
```

```
Get string representation of a sub-surface

w - sub-surface index (ss_t)

Return String representation of the sub-surface type 
```

### UI_TRACKED_SFC_BOX

```c
int ui_tracked_sfc_box(uint wlines, uint wcols, uint wbegy, uint wbegx, const char *
                       wtitle)
```

```
Create a new surface with a bordered window

wlines - number of lines for the window
 wcols - number of columns for the window
 wbegy - starting Y position for the window
 wbegx - starting X position for the window
wtitle - title for the window

Return 0 on success, -1 on error

This function creates a new surface and adds a box window to it. It checks if the maximum number of surfaces has been exceeded and adjusts the window size based on the screen size. The new surface is stored in the global ui_surface array, and the surface pointer (sfc_ptr) is incremented. The window is then rendered on the screen.
```

### UI_TRACKED_SFC_SPLIT_BOX

```c
int ui_tracked_sfc_split_box(uint wlines, uint wcols, uint split_y, uint split_x, uint wbegy, uint wbegx, const char *wtitle)
```

```
Create a new surface with a split box window

 wlines - number of lines for the main window
  wcols - number of columns for the main window
split_y - Y position for the split line
split_x - X position for the split line (not implemented yet)
  wbegy - Starting Y position for the window
  wbegx - Starting X position for the window
 wtitle - Title for the window

Return 0 on success, -1 on error

This function creates a new surface and adds a split box window to it. It checks if the maximum number of surfaces has been exceeded and adjusts the window size based on the screen size. The new surface is stored in the global ui_surface array, and the surface pointer (sfc_ptr) is incremented. The main window and the split window are then rendered on the screen, with a separator line displayed at the specified Y position.

```

### UI_XTERM256_IDX_TO_RGB

```c
RGB ui_xterm256_idx_to_rgb(uint idx)
```

```
Convert XTerm 256 color index to RGB

idx - XTerm 256 color index

Return RGB color

This function converts an XTerm 256 color index to an RGB color. It first checks if the index is in the standard 16 colors, then checks if it's in the 6x6x6 color cube, and finally checks if it's in the gray ramp. 
```

### UI_WSCRL

```c
int ui_wscrl(UiSurface *s, ss_t w, int n)
```

```
Scrolls the page up or down by n or -n lines respectively.

Returns 0 on success or a negative error code on failure.

NOTE1: The function ui_wscrl(sfc, sst, -n) has no equivalent in Notcurses
as ncplane_scrollup() does not allow negative numbers. Notcurses has no equivalent of a function to scroll down, and having to implement that capability on the fly is enough to distract you from your application. No problem, the UAL_UI implements the functionality for you.

NOTE2: Scrolling direction can be confusing, especially for students.
It need not be. Just remember, "Cursor down Scroll up", and "Cursor up Scroll down".
```

### UI_UNICODE_TO_UTF8_GCLUSTER

```c
int ui_unicode_to_utf8_gcluster(uint32_t cp, GCluster *g)
```

```
Convert a Unicode code point to a UTF-8 encoded GCluster.

cp - Unicode code point to convert
 g - pointer to a GCluster structure where the UTF-8 encoded result will be stored

Return The number of bytes used in the UTF-8 encoding, or 0 if the code point is invalid

This function takes a Unicode code point (cp) and converts it into its corresponding UTF-8 representation, storing the result in the provided GCluster structure (g). The function handles different ranges of Unicode code points and encodes them according to the UTF-8 specification. It returns the number of bytes used in the UTF-8 encoding, which can be 1, 2, 3, or 4 bytes, depending on the value of the code point. If the code point is invalid (greater than 0x10FFFF), the function returns 0
```

------------------------------------------------------

### ui_ncurses.c

```c

void fast_exit(UiSurface *s)

uint ui_add_pair(uint fg, uint bg)

int ui_bkgd(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgdset(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgrnd(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgrndset(UiSurface *s, ss_t w, const UiCell *cell)

UiCell ui_cell_from_ucp(const wchar_t *ucp, const uint32_t *fg, const uint32_t *bg)

int ui_chg_color(uint16_t color_idx, uint32_t *color)

int ui_chg_pair(uint pair, uint fg, uint bg)

int ui_clear()

int ui_color_content(uint color, uint *r, uint *g, uint *b)

int ui_color_from_rgb(RGB *rgb)

int ui_curs_set(int visibility)

int ui_cursor_enable(UiSurface *s, ss_t w, bool visible)

int ui_cursor_enable_yx(UiSurface *s, ss_t w, uint y, uint x, bool visible)

int ui_cursor_move(UiSurface *s, ss_t w, uint y, uint x)

void ui_def_prog_mode()

int ui_doupdate()

void ui_endwin()

int ui_erase()

UiBackend ui_get_backend()

void ui_get_caps(UiCaps *caps)

uint32_t ui_get_color(uint16_t color_idx)

void ui_get_screen_size(uint *lines, uint *cols)

int ui_getcchar(const UiCell *cell, wchar_t *wstr, attr_t *attrs, short *pair, const 
                void *opts)

int ui_getmaxx(UiSurface *s, ss_t w)

int ui_getmaxy(UiSurface *s, ss_t w)

void ui_getmaxyx(UiSurface *s, ss_t w, uint *lines, uint *cols)

void ui_getyx(UiSurface *s, ss_t w, uint *lines, uint *cols)

RGB ui_hex_to_rgb(char *s)

int ui_idcok(UiSurface *s, ss_t w, bool enable)

int ui_idlok(UiSurface *s, ss_t w, bool enable)

struct UiRuntime *ui_init(const UiConfig *cfg, SIO *sio)

int ui_init_color(uint color, uint r, uint g, uint b)

int ui_init_pair(uint pair, uint fg, uint bg)

int ui_keypad(UiSurface *s, ss_t w, bool enable)

SCREEN *ui_ncurses_get_screen()

PANEL *ui_ncurses_surface_get_panel(const UiSurface *s, ss_t w)

WINDOW *ui_ncurses_surface_get_win(const UiSurface *s, ss_t w)

int ui_pair_content(uint pair, uint *fg, uint *bg)

int ui_pair_from_hex(const char *fg, const char *bg)

void ui_render()

int ui_resume()

int ui_scrollok(UiSurface *s, ss_t w, bool enable)

int ui_setcchar(UiCell *cell, const wchar_t *wstr, const attr_t attrs, short pair, 
                const void *opts)

int ui_setscrreg(UiSurface *s, ss_t w, uint top, uint bottom)

void ui_shutdown()

int ui_surface_addpad(UiSurface *s, ss_t w, uint view_win, uint lines, uint cols, uint 
                      begy, uint begx)

int ui_surface_addwin(UiSurface *s, ss_t w, uint p, uint lines, uint cols, uint y, 
                      uint x)

UiSurface *ui_surface_box(UiSurface *parent, uint p, uint lines, uint cols, uint y, 
                          uint x, const char *wtitle)

void ui_surface_destroy(UiSurface *s)

int ui_surface_hide(UiSurface *s, ss_t w)

int ui_surface_move(UiSurface *s, ss_t w, uint y, uint x)

UiSurface *ui_surface_new(ss_t w, UiSurface *parent, uint p, uint lines, uint cols, 
                          uint y, uint x)

int ui_surface_resize(UiSurface *s, ss_t w, uint lines, uint cols)

int ui_surface_show(UiSurface *s, ss_t w)

int ui_suspend()

int ui_top_surface(UiSurface *s, ss_t w)

void ui_update_panels()

int ui_wclear(UiSurface *s, ss_t w)

int ui_werase(UiSurface *s, ss_t w)

int ui_wmove(UiSurface *s, ss_t w, uint y, uint x)

int ui_wnoutrefresh(UiSurface *s, ss_t w)
```


------------------------------------------------------

### ui_ncurses_display.c

```c
int ui_display_ch(UiSurface *s, ss_t w, const char c)

int ui_display_ch_yx(UiSurface *s, ss_t w, uint y, uint x, const char c)

int ui_display_text(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_display_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)

int ui_display_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)

* int ui_mvwadd_wch(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)
* int ui_mvwadd_wchnstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cmplx_buf, uint n)
* int ui_mvwadd_wchstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cmplx_buf)
* int ui_wadd_wchnstr(UiSurface *s, ss_t w, const UiCell *cmplx_buf, uint n)
* int ui_wadd_wchstr(UiSurface *s, ss_t w, const UiCell *cmplx_buf)


int ui_mvwaddch(UiSurface *s, ss_t w, uint y, uint x, const char c)

int ui_mvwaddnstr(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_mvwaddnwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr, int m)

int ui_mvwaddstr(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *str, int m)

int ui_mvwaddwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr)

void ui_restore_wins()

int ui_wadd_wch(UiSurface *s, ss_t w, const UiCell *cell)

int ui_waddnstr(UiSurface *s, ss_t w, const char *text, int m)

int ui_waddnwstr(UiSurface *s, ss_t w, const wchar_t *wstr, int m)

int ui_waddstr(UiSurface *s, ss_t w, const char *text)

int ui_waddwstr(UiSurface *s, ss_t w, const wchar_t *wstr)

int ui_wclrtobot(UiSurface *s, ss_t w)

int ui_wclrtoeol(UiSurface *s, ss_t w)
```

------------------------------------------------------

### ui_ncurses_input.c

```c

static UiKey translate_key(int ch)

int ui_get_event(UiSurface *s, ss_t w, UiChyron *chyron, UiEvent *ev, int timeout_ms)

int ui_get_event_no_mouse(UiSurface *s, ss_t w, UiEvent *ev)

int ui_mice_enable(int mask)

int ui_mousemask(int mask)
```

------------------------------------------------------

### ui_notcurses.c

```c
void ui_abs_yx(UiSurface *s, ss_t w, int *y, int *x)

uint ui_add_pair(uint fg, uint bg)

int ui_bkgd(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgdset(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgrnd(UiSurface *s, ss_t w, const UiCell *cell)

int ui_bkgrndset(UiSurface *s, ss_t w, const UiCell *cell)

UiCell ui_cell_from_ucp(const wchar_t *ucp, const uint32_t *fg, const uint32_t *bg)

int ui_clear()

uint ui_color_from_rgb(RGB *rgb)

int ui_curs_set(int visible)

int ui_cursor_enable(UiSurface *s, ss_t w, bool visible)

int ui_cursor_enable_yx(UiSurface *s, ss_t w, uint y, uint x, bool visible)

int ui_cursor_move(UiSurface *s, ss_t w, uint y, uint x)

void ui_cursor_yx(int *y, int *x)

void ui_def_prog_mode()

void ui_endwin()

int ui_erase()

UiBackend ui_get_backend()

void ui_get_caps(UiCaps *caps)

int ui_get_nccell(

void ui_get_screen_size(uint *lines, uint *cols)

int ui_getmaxx(UiSurface *s, ss_t w)

int ui_getmaxy(UiSurface *s, ss_t w)

void ui_getmaxyx(UiSurface *s, ss_t w, uint *y, uint *x)

void ui_getyx(UiSurface *s, ss_t w, uint *y, uint *x)

int ui_idcok(UiSurface *s, ss_t w, bool enable)

int ui_idlok(UiSurface *s, ss_t w, bool enable)

UiRuntime *ui_init(const UiConfig *cfg, SIO *sio)

int ui_keypad(UiSurface *s, ss_t w, bool enable)

void ui_render()

int ui_resume()

int ui_scrollok(UiSurface *s, ss_t w, bool enable)

int ui_set_nccell(UiSurface *sfc, ss_t w, UiCell *cell, const wchar_t *wstr,
    const UiStyle style, short pair)

int ui_setscrreg(UiSurface *s, ss_t w, uint top, uint bottom)

void ui_shutdown()

int ui_surface_addpad(UiSurface *s, ss_t w, uint p, uint lines, uint cols, uint y, 
                      uint x)

int ui_surface_addwin(UiSurface *s, ss_t w, uint p, uint lines, uint cols, uint y, 
                      uint x)

UiSurface *ui_surface_box(UiSurface *parent, uint p, uint lines, uint cols, uint y, 
                          uint x, const char *wtitle)

void ui_surface_destroy(UiSurface *s)

int ui_surface_hide(UiSurface *s, ss_t w)

int ui_surface_move(UiSurface *s, ss_t w, uint y, uint x)

UiSurface *ui_surface_new(ss_t w, UiSurface *parent, uint p, uint lines, uint cols, 
                          uint y, uint x)

int ui_surface_resize(UiSurface *s, ss_t w, uint lines, uint cols)

int ui_surface_show(UiSurface *s, ss_t w)

int ui_suspend()

int ui_top_surface(UiSurface *s, ss_t w)

void ui_update_panels()

int ui_wclear(UiSurface *s, ss_t w)

int ui_werase(UiSurface *s, ss_t w)

int ui_wmove(UiSurface *s, ss_t w, uint y, uint x)

int ui_wscrl(UiSurface *s, ss_t w, int r)
```

------------------------------------------------------

### ui_notcurses_display.c

```c

int mk_chimera(UiCell *cell, char c)

struct ncvisual *ui_display_image(struct notcurses *nc, UiMultiMedia *mm, const char *
                                  image_file, int y, int x, int begy, int begx)

int ui_display_ch(UiSurface *s, ss_t w, char c)

int ui_display_ch_yx(UiSurface *s, ss_t w, uint y, uint x, char c)

int ui_display_text(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_display_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_display_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_mvwadd_wch(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)

int ui_mvwadd_wchnstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell, uint m)

int ui_mvwadd_wchstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)

int ui_mvwaddch(UiSurface *s, ss_t w, uint y, uint x, const char c)

int ui_mvwaddnstr(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_mvwaddnwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr, int m)

int ui_mvwaddstr(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_mvwaddwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr)

void ui_restore_wins()

int ui_wadd_wch(UiSurface *s, ss_t w, const UiCell *cell)

int ui_wadd_wchnstr(UiSurface *s, ss_t w, const UiCell *cell, uint m)

int ui_wadd_wchstr(UiSurface *s, ss_t w, const UiCell *cell)

# int ui_waddch(UiSurface *s, ss_t w, const char c)

int ui_waddnstr(UiSurface *s, ss_t w, const char *text, int m)

int ui_waddnwstr(UiSurface *s, ss_t w, const wchar_t *wstr, int m)

int ui_waddstr(UiSurface *s, ss_t w, const char *text)

int ui_waddwstr(UiSurface *s, ss_t w, const wchar_t *wstr)

int ui_wclrtobot(UiSurface *s, ss_t w)

int ui_wclrtoeol(UiSurface *s, ss_t w)
```

------------------------------------------------------

### ui_notcurses_input.c

```c

static UiKey translate_nckey(uint32_t id, const ncinput *ni)

int ui_get_event(UiSurface *s, ss_t w, UiChyron *chyron, UiEvent *ev, int timeout_ms)

int ui_get_event_no_mouse(UiSurface *target, ss_t w, UiEvent *ev)

uint ui_get_plane_idx(UiSurface *s, struct ncplane *plane)

int ui_getch()

int ui_mice_enable(int mask)

int ui_mousemask(int mask)

NcPlane *ui_ncplane_clicked(UiSurface *s, ss_t w, ncinput *ni)
```

------------------------------------------------------
