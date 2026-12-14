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

## Data Structures

## UiCaps

```c
typedef struct {
    bool truecolor;       /**< backend can display 24-bit RGB colors */
    bool palette256;      /**< backend supports at least 256 palette entries */
    bool mouse;           /**< backend can deliver mouse events */
    bool unicode;         /**< backend handles full Unicode / UTF-8 correctly */
    bool resize;          /**< backend emits UIKEY_RESIZE on terminal resize */
    int color_pairs;      /**< max simultaneous color pairs; 0 = unlimited */
    bool pad_relative_yx; /**< pad coordinates relative to viewport */
} UiCaps;
```



## UiConfig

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

## UiRuntime

```c
// NCurses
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

// Notcurses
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

### UiSurfaceMeta

```c
The UiSurfaceMeta structure contains metadata about a UI surface, including its position (y, x), size (lines, cols), background cell, visibility status, name, and title. This structure is used to store information about individual surfaces within the terminal UI library, allowing for easy management and manipulation of their properties.

The only difference between the NCurses and Notcurses structures is the data type
of the bkgd_cell member. However, the UAL_UI provides a consistent interface for
both by creating the UiCell data type which is a typedef for cchar_t in NCurses and nccell in Notcurses. This allows developers to use the same code for both libraries without worrying about the underlying data types.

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

### UiSurface

```c

The UiSurface structure contains a collection of windows, panels, pads, and planes, that are related and generally displayed together.
It contains pointers to the associated panels and windows, a pointer to the runtime state, metadata about the surface (position, size, background cell, visibility, name, title), a pointer to the parent surface (if any), an index indicating the type of surface, and a count of sub-surfaces. This structure is used to manage and manipulate individual surfaces within the terminal UI library.

// NCurses

struct UiSurface {
    union {
        struct {    // DEPRECATED - will probably be removed
                    // and replaced with user named sub-surface identifiers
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
                    // and replaced with user named sub-surface identifiers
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

// Notcurses

struct UiSurface {
    union {
        struct {    // DEPRECATED - will probably be removed
                    // and replaced with user named sub-surface identifiers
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

```c
typedef struct {
    bool active;                  /**< whether the key binding is active */
    char text[CHYRON_KEY_MAXLEN]; /**< command text associated with the key code */
    uint keycode;                 /**< key code associated with the command */
    uint end_pos;                 /**< end position of the command text */
    UiCell cell_base;             /**< cell base for colors/attributes */
} UiChyronKey;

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

## UiCell

The following structures define the UiCell data type, which is a typedef for cchar_t in NCurses and nccell in Notcurses. The UiCell structure contains a union of different representations of a character, including a Unicode code point, an extended grapheme cluster, and an array of bytes. It also contains attributes and color information for the character.

NOTE: The Notcurses UiCell represents only part of the nccell structure. For
multi-byte sequences longer than 4 bytes Notcurses stores the additional bytes
into a linked memory pool of extensions. By 

```c
// NCurses
struct UiCell {
    union {
        uint32_t gcluster;
        uint32_t u32;
        uint8_t u8[4];
        char c[4];
    };
    attr_t attres;
    uint16_t pair;
};

// Notcurses
struct UiCell {
    union {
        uint32_t gcluster;
        uint32_t u32;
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


## Data Types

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

## Functions

### UI Drawing Functions - Taxonomy

We decided to use the NCurses naming convention for the UAL_UI drawing functions
because it is widely known and used by developers and the taxonomy of NCurses
drawing functions is easy to understood and remember.

The NCurses library provides a some drawing functions that are not available in Notcurses, such as ui_add_wchstr() and ui_mvwadd_wchnstr(). These are useful functionss, so we have included them in the UAL_UI.

#### UI Drawing Functions Naming Convention

```
Examples:

    mvwaddch()
          ch   character to add

    mvwaddnstr()
          n...   at most n characters
           str   string
```

#### Decoding and Encoding UI Drawing Function Names

```
    mvwadd_wchnstr()
    mv.... .......   move the cursor to the specified position before drawing
    ..w... .......   destination window or plane
    ...add .......   action
    ...... wch....   wide character cchar_t
    ...... ...n...   at most n characters
    ...... ....str   string
```

#### Parameterization of UI Drawing Functions

```
       s (UiSurface *) surfaceto draw on.
       w (ss_t) sub-surface identifier to draw on.
       y (uint) vertical line or row
       x (uint) horizontal position or column
       c (char) character
      wc (wchar_t *) wide character
    text (char *)string
    cell (cchar_t *) NCurses complex character
    cell (NcCell *) NotCurses NcCell
       n (int) number of characters
       m (int) at most characters
```

## UI Drawing Functions

```c
int ui_wclrtobot(UiSurface *s, ss_t w) 

Clear to the bottom of the window in a surface window

s - surface to modify
w - window index within the surface

Return 0 on success, -1 on error
```

```c
int ui_wclrtoeol(UiSurface *s, ss_t w)

Clear to the end of the line in a surface window

s - surface to modify.
w - window index within the surface.

Return 0 on success, -1 on erro.
```

## Text Character Drawing Function (char)

```c
int ui_draw_ch_yx(UiSurface *s, ss_t w, uint y, uint x, const char c) 

Draw a character at a specific position in a surface window

s - surface to modify
w - window index within the surface
y - y-coordinate (row) to draw the character
x - x-coordinate (column) to draw the character
c - character to draw

Rreturn 0 on success, -1 on error
```

## Text String Drawing Functions (char *)

```c
int ui_draw_text(UiSurface *s, ss_t w, uint y, uint x, const char *text) 

Draw a text string in a surface window

   s - surface to modify
   w - window index within the surface
text - text string to draw

Return 0 on success, -1 on err
```

```c
int ui_draw_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n) 

Draw a text string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the text
   x - x-coordinate (column) to draw the text
text - text string to draw

Return 0 on success, -1 on error
```

```c
int ui_draw_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)

Draw a text string at a specific position in a surface window, filling the remaining space with spaces if the string is shorter than n

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the text
   x - x-coordinate (column) to draw the text
text - text string to draw
   n - number of characters to draw, padding with spaces if necessary

Return 0 on success, -1 on error
```

## Character Drawing Function

```c
int ui_mvwaddch(UiSurface *s, ss_t w, uint y, uint x, const char c)

Draw a character in a surface window

s - surface to modify
w - window index within the surface
c - character to draw

Return 0 on success, -1 on error
```

## ASCII Text Drawing Functions

```c
int ui_waddstr(UiSurface *s, ss_t w, const char *text) {

Draw a text string in a surface window

   s - surface to modify
   w - window index within the surface
text - text string to draw

Return 0 on success, -1 on error
```

```c
int ui_waddnstr(UiSurface *s, ss_t w, const char *text, int m)

Draw a text string in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
text - text string to draw
   m - maximum number of characters to draw from the text string

Return 0 on success, -1 on error
```

```c
int ui_mvwaddstr(UiSurface *s, ss_t w, uint y, uint x, const char *text) 

Draw a text string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the text
   x - x-coordinate (column) to draw the text
text - text string to draw

Return 0 on success, -1 on error
```

```c
int ui_mvwaddnstr(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

Draw a text string at a specific position in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the text
   x - x-coordinate (column) to draw the text
text - text string to draw
   m - maximum number of characters to draw from the text string

Return 0 on success, -1 on error
```

```c
int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *str, int m)

Draw a text string at a specific position in a surface window, filling the remaining space with spaces if the string is shorter than m

  s - surface to modify
  w - window index within the surface
  y - y-coordinate (row) to draw the text
  x - x-coordinate (column) to draw the text
str - text string to draw
  m - number of characters to draw, padding with spaces if necessary

Return 0 on success, -1 on error
```

## Wide Character Drawing Functions (wchar_t *)

```c
int ui_waddwstr(UiSurface *s, ss_t w, const wchar_t *wstr)

Draw a wide-character string in a surface window

   s - surface to modify
   w - window index within the surface
wstr - wide-character string to draw

Return 0 on success, -1 on error
```

```c
int ui_mvwaddwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr) 
Draw a wide-character string at a specific position in a surface window

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the wide-character string
   x - x-coordinate (column) to draw the wide-character string
wstr - wide-character string to draw

Return 0 on success, -1 on error
```

```c
int ui_waddnwstr(UiSurface *s, ss_t w, const wchar_t *wstr, int m)

Draw a wide-character string in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
wstr - wide-character string to draw
   m - maximum number of wide characters to draw from the wide-character string

Return 0 on success, -1 on error
```

```c
int ui_mvwaddnwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr, int m)

Draw a wide-character string at a specific position in a surface window, with a maximum length

   s - surface to modify
   w - window index within the surface
   y - y-coordinate (row) to draw the wide-character string
   x - x-coordinate (column) to draw the wide-character string
wstr wide-character string to draw
   m - maximum number of wide characters to draw from the wide-character string

Return 0 on success, -1 on error
```

## UiCell Drawing Functions (cchar_t / nccell)

```c
int ui_wadd_wch(UiSurface *s, ss_t w, const UiCell *cell) 

Draw a complex character in a surface window

   s - surface to modify
   w - window index within the surface
cell - complex character (UiCell) to draw

Return 0 on success, -1 on error


```





### ui_common.c

```c
void ui_abend(int ec, char *s)

Abnormal termination of the program.

ec - error code to pass to exit()
 s - string containing an error message

This function is called when a fatal error occurs.
It prints an error message to the standard error stream, does what it can to clean-up terminal IO states, and exits the program as gracefully as possible with the specified exit code.
```


```c
bool ui_action_disposition(char *title, char *action_str)

Notifies the user of how an action was disposed.

     title - displayed on the top line of the window, interrupting the top border.
action_str - what happened, for example: "Download complete", or "Network Connection Failed"
```

```c
void ui_activate_all_chyron_keys(UiChyron *chyron)

Activate all keys in the chyron structure

chyron - name of the chyron structure
```

```c
void ui_activate_chyron_key(UiChyron *chyron, uint k)

Activate a single key in the chyron structure

chyron - name of the chyron structure
     k - chyron key to activate
```

```c
int ui_answer_yn(char *msg0, char *msg1, char *msg2, char *msg3)

Prompt the user for a Yes or No answer.

msg[0-3] - message string to display in the dialog window.
```

```c
void ui_apply_gamma(RGB *rgb)

Applies gamma correction to the RGB color specified.

rgb - pointer to the RGB color structure

If the color components, red, green, and blue are equal, the GRAY_GAMMA number is applied to all three. Otherwise, the individual gamma numbers, RED_GAMMA, GREEN_GAMMA, and BLUE_GAMMA, stored in the rgb struct, are applied to red, green, and blue components respectively.
```

```c
int ui_assign_chyron_win(UiChyron *chyron, UiSurface *sfc, ss_t w, char *y)

Assign surface and window to chyron structure
    chyron - pointer to UiChyron structure
       sfc - pointer to UiSurface structure
       win - window index (WIN or BOX)
         y - line number for chyron display

Returns 0 on success, -1 on error

Assigns the specified surface and window to the chyron structure. It also sets the line number for displaying the chyron. If the input string y is "-", it sets the line number to the last line of the surface. Otherwise, it converts the string y to an integer and sets it as the line number, ensuring it does not exceed the maximum line number of the surface.
```

```c
int ui_border_draw(UiSurface *sfc)

Draw a border around the specified window

    sfc - pointer to the UiSurface structure
      w - window identity within the surface

Draws a border around the specified window using the box drawing characters specified in the system internal objects structure, SIO, during UAL_UI initialization.

The 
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

```c
int ui_border_title(UiSurface *sfc, const char *title)

```

```c
int ui_border_ysplit(UiSurface *sfc, uint y)

```

```c
int ui_border_ysplit_text(UiSurface *sfc, char *text, uint separator_line)

```

```c
int ui_cm_surface_destroy(UiSurface *sfc)

```

```c
void ui_compile_chyron(UiChyron *chyron)
```

```c
void ui_deactivate_all_chyron_keys(UiChyron *chyron)
```

```c
void ui_deactivate_chyron_key(UiChyron *chyron, uint k)
```

```c
UiChyron *ui_destroy_chyron(UiChyron *chyron)

```

```c
void ui_display_chyron(UiSurface *sfc, ss_t w, UiChyron *chyron, uint line, uint col)

```

```c
int ui_display_error(char *msg0, char *msg1, char *msg2, char *msg3)

```

```c
void ui_destroy_curses()

```

```c
int ui_get_chyron_key(UiChyron *chyron, uint x)

```

```c
bool ui_init_clr_palette(SIO *sio)

```

```c
void ui_initialize_sio(SIO *sio)

```

```c
bool ui_is_set_chyron_key(UiChyron *chyron, uint k)

```

```c
char *ui_iso8601_timestamp(char *buf, size_t n, bool local)

```

```c
void ui_mbc_to_wc(wchar_t wc[2], const char mbc)

```

```c
uint ui_mbstr_to_cellstr(UiSurface *sfc, ss_t w, UiCell *cmplx_buf, const char *str, 
                         const UiCell *cell_base, uint *p, const uint atmost)

```

```c
wchar_t *ui_mbstr_to_wcstr(const char *mb_str)

```

```c
UiChyron *ui_new_chyron(UiSurface *sfc, ss_t w)

```

```c
FILE *ui_open_log()

```

```c
void ui_parse_ansi(char *ansi_str, attr_t *attr, uint *cpx)

```

```c
int ui_perror(char *emsg_str)

```

```c
uint ui_rgb_to_xterm256_idx(RGB *rgb)

```

```c
void ui_set_chyron_key(UiChyron *chyron, uint k, char *s, uint kc)

```

```c
void ui_set_chyron_key_cb(UiChyron *chyron, uint k, char *s, uint kc, UiCell cell_base)

```

```c
const char *ui_sub_surface_str(ss_t w)

```

```c
int ui_tracked_sfc_box(uint wlines, uint wcols, uint wbegy, uint wbegx, const char *
                       wtitle)

```

```c
int ui_tracked_sfc_split_box(uint wlines, uint wcols, uint split_y, uint split_x, uint 
                             wbegy, uint wbegx, const char *wtitle)

```

```c
void ui_unset_chyron_key(UiChyron *chyron, uint k)

```

```c
RGB ui_xterm256_idx_to_rgb(uint idx)
```


```c
int ui_wscrl(UiSurface *s, ss_t w, int n)

Scrolls the page up or down by n or -n lines respectively.

Returns 0 on success or a negative error code on failure.

NOTE1: The function ui_wscrl(sfc, sst, -n) has no equivalent in Notcurses
as ncplane_scrollup() does not allow negative numbers. Notcurses has no equivalent of a function to scroll down, and having to implement that capability on the fly is enough to distract you from your application. No problem, the UAL_UI implements the functionality for you.

NOTE2: Scrolling direction can be confusing, especially for students.
It need not be. Just remember, "Cursor down Scroll up", and "Cursor up Scroll down".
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

### ui_ncurses_draw.c

```c
int ui_draw_ch(UiSurface *s, ss_t w, const char c)

int ui_draw_ch_yx(UiSurface *s, ss_t w, uint y, uint x, const char c)

int ui_draw_text(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_draw_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)

int ui_draw_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int n)

int ui_mvwadd_wch(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)

int ui_mvwadd_wchnstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cmplx_buf, 
                      uint n)

int ui_mvwadd_wchstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cmplx_buf)

int ui_mvwaddch(UiSurface *s, ss_t w, uint y, uint x, const char c)

int ui_mvwaddnstr(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_mvwaddnwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr, int m)

int ui_mvwaddstr(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_mvwaddstr_fill(UiSurface *s, ss_t w, uint y, uint x, const char *str, int m)

int ui_mvwaddwstr(UiSurface *s, ss_t w, uint y, uint x, const wchar_t *wstr)

void ui_restore_wins()

int ui_wadd_wch(UiSurface *s, ss_t w, const UiCell *cell)

int ui_wadd_wchnstr(UiSurface *s, ss_t w, const UiCell *cmplx_buf, uint n)

int ui_wadd_wchstr(UiSurface *s, ss_t w, const UiCell *cmplx_buf)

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

### ui_notcurses_draw.c

```c

int mk_chimera(UiCell *cell, char c)

struct ncvisual *ui_display_image(struct notcurses *nc, UiMultiMedia *mm, const char *
                                  image_file, int y, int x, int begy, int begx)

int ui_draw_ch(UiSurface *s, ss_t w, char c)

int ui_draw_ch_yx(UiSurface *s, ss_t w, uint y, uint x, char c)

int ui_draw_text(UiSurface *s, ss_t w, uint y, uint x, const char *text)

int ui_draw_text_fill(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

int ui_draw_text_n(UiSurface *s, ss_t w, uint y, uint x, const char *text, int m)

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

int ui_waddch(UiSurface *s, ss_t w, const char c)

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
