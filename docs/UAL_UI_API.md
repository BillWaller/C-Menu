![UAL_UI](../screenshots/UAL_UI_header.png)

# UAL_UI API REFERENCE

<!-- mtoc-start -->

* [Introduction](#introduction)
* [The API Reference](#the-api-reference)
* [Internal Data Structures](#internal-data-structures)
  * [UiCaps (Capabilities)](#uicaps-capabilities)
  * [UiConfig (Configuration)](#uiconfig-configuration)
  * [UiRuntime (Top level data structure)](#uiruntime-top-level-data-structure)
    * [NCurses UiRuntime (Internal)](#ncurses-uiruntime-internal)
    * [Notcurses UiRuntime (Internal)](#notcurses-uiruntime-internal)
  * [UiSurfaceMeta (Internal)](#uisurfacemeta-internal)
    * [NCurses UiSurfaceMeta Structure (Internal)](#ncurses-uisurfacemeta-structure-internal)
    * [NotCurses UiSurfaceMeta Structure (Internal)](#notcurses-uisurfacemeta-structure-internal)
  * [UiSurface (Internal)](#uisurface-internal)
  * [INTERNAL_SUB_SURFACE_LIST (Internal)](#internal_sub_surface_list-internal)
  * [USER_DEFINED_SUB_SURFACE_LIST (External)](#user_defined_sub_surface_list-external)
  * [MODIFIED USER_DEFINED_SUB_SURFACE_LIST (External)](#modified-user_defined_sub_surface_list-external)
  * [UiSurface Structure (Internal)](#uisurface-structure-internal)
    * [NCurses UiSurface Structure (Internal)](#ncurses-uisurface-structure-internal)
    * [Notcurses UiSurface Structure (Internal)](#notcurses-uisurface-structure-internal)
  * [UiChyron](#uichyron)
    * [UiChyronKey Structure (Internal)](#uichyronkey-structure-internal)
    * [UiChyron Structure (Internal)](#uichyron-structure-internal)
  * [UiCell Structure (Internal)](#uicell-structure-internal)
    * [NCurses UiCell Structure (Internal)](#ncurses-uicell-structure-internal)
    * [Notcurses UiCell Structure (Internal)](#notcurses-uicell-structure-internal)
* [Display Functions](#display-functions)
  * [Displayable Data Types](#displayable-data-types)
  * [UI Display Functions - Naming Convention](#ui-display-functions---naming-convention)
  * [UI Display Function Names - Decoding](#ui-display-function-names---decoding)
  * [UI Display Functions - Parameterization](#ui-display-functions---parameterization)
  * [UI_WCLRTOBOT](#ui_wclrtobot)
  * [UI_WCLRTOEOL](#ui_wclrtoeol)
* [Display Functions (char)](#display-functions-char)
  * [UI_DISPLAY_CH_YX (char)](#ui_display_ch_yx-char)
* [Display Functions - Text String](#display-functions---text-string)
  * [UI_DISPLAY_TEXT (char *)](#ui_display_text-char-)
  * [UI_DISPLAY_TEXT_N (char *)](#ui_display_text_n-char-)
  * [UI_DISPLAY_TEXT_FILL (char *)](#ui_display_text_fill-char-)
* [UI_DISPLAY (char *)](#ui_display-char-)
* [Display Functions (chtype)](#display-functions-chtype)
  * [UI_ADDCH (chtype)](#ui_addch-chtype)
  * [UI_WADDCH (chtype)](#ui_waddch-chtype)
  * [UI_MVWADDCH (chtype)](#ui_mvwaddch-chtype)
* [Display Functions - ASCII Text](#display-functions---ascii-text)
  * [UI_WADDSTR (char *)](#ui_waddstr-char-)
  * [UI_WADDNSTR (char *)](#ui_waddnstr-char-)
  * [UI_MVWADDSTR (char *) ](#ui_mvwaddstr-char--)
  * [UI_MVWNADDSTR (char *)](#ui_mvwnaddstr-char-)
  * [UI_MVWADDSTR_FILL (char *)](#ui_mvwaddstr_fill-char-)
* [Display Functions - Wide Character](#display-functions---wide-character)
  * [UI_WADDWSTR (wchar_t *)](#ui_waddwstr-wchar_t-)
  * [UI_MVWADDWSTR (wchar_t *)](#ui_mvwaddwstr-wchar_t-)
  * [UI_WADDNWSTR (wchar_t *)](#ui_waddnwstr-wchar_t-)
  * [UI_MVWADDNWSTR (wchar_t *)](#ui_mvwaddnwstr-wchar_t-)
* [Display Functions - Cells](#display-functions---cells)
  * [UI_WADD_WCH (UiCell *)](#ui_wadd_wch-uicell-)
  * [UI_MVWADD_WCH (UiCell *)](#ui_mvwadd_wch-uicell-)
  * [UI_WADD_WCHSTR (UiCell *)](#ui_wadd_wchstr-uicell-)
  * [UI_WADD_WCHNSTR (UiCell *)](#ui_wadd_wchnstr-uicell-)
  * [UI_MVWADD_WCHSTR (UiCell *)](#ui_mvwadd_wchstr-uicell-)
  * [UI_MVWADD_WCNHSTR (UiCell *)](#ui_mvwadd_wcnhstr-uicell-)
* [UI Functions - Borders](#ui-functions---borders)
  * [UI_BORDER_DISPLAY](#ui_border_display)
  * [UI_BORDER_TITLE](#ui_border_title)
  * [UI_BORDER_YSPLIT](#ui_border_ysplit)
  * [UI_BORDER_YSPLIT_TEXT](#ui_border_ysplit_text)
* [Chyron Functions](#chyron-functions)
  * [UI_ACTIVATE_ALL_CHYRON_KEYS](#ui_activate_all_chyron_keys)
  * [UI_ACTIVATE_CHYRON_KEY](#ui_activate_chyron_key)
  * [UI_ASSIGN_CHYRON_WIN](#ui_assign_chyron_win)
  * [UI_COMPILE_CHYRON](#ui_compile_chyron)
  * [UI_DEACTIVATE_ALL_CHYRON_KEYS](#ui_deactivate_all_chyron_keys)
  * [UI_DEACTIVATE_CHYRON_KEY](#ui_deactivate_chyron_key)
  * [UI_DESTROY_CHYRON](#ui_destroy_chyron)
  * [UI_DISPLAY_CHYRON](#ui_display_chyron)
  * [UI_GET_CHYRON_KEY](#ui_get_chyron_key)
  * [UI_IS_SET_CHYRON_KEY](#ui_is_set_chyron_key)
  * [UI_NEW_CHYRON](#ui_new_chyron)
  * [UI_SET_CHYRON_KEY](#ui_set_chyron_key)
  * [UI_SET_CHYRON_KEY_CB](#ui_set_chyron_key_cb)
  * [UI_UNSET_CHYRON_KEY](#ui_unset_chyron_key)
* [UI_Functions - Lifetime](#ui_functions---lifetime)
  * [UI_CM_SURFACE_DESTROY](#ui_cm_surface_destroy)
  * [UI_DESTROY_CURSES](#ui_destroy_curses)
  * [UI_ENDWIN](#ui_endwin)
  * [UI_INIT](#ui_init)
  * [UI_INITIALIZE_SIO](#ui_initialize_sio)
  * [UI_INIT_CLR_PALETTE](#ui_init_clr_palette)
  * [UI_SURFACE_NEW](#ui_surface_new)
  * [UI_SURFACE_ADDPAD](#ui_surface_addpad)
  * [UI_SURFACE_ADDWIN](#ui_surface_addwin)
  * [UI_SURFACE_BOX](#ui_surface_box)
  * [UI_TRACKED_SFC_BOX](#ui_tracked_sfc_box)
  * [UI_TRACKED_SFC_SPLIT_BOX](#ui_tracked_sfc_split_box)
  * [UI_SURFACE_RESIZE](#ui_surface_resize)
  * [UI_SURFACE_HIDE](#ui_surface_hide)
  * [UI_SURFACE_MOVE](#ui_surface_move)
  * [UI_SURFACE_SHOW](#ui_surface_show)
  * [UI_TOP_SURFACE](#ui_top_surface)
  * [UI_RESTORE_WINS](#ui_restore_wins)
  * [UI_RESUME](#ui_resume)
  * [UI_SUSPEND](#ui_suspend)
  * [UI_SHUTDOWN](#ui_shutdown)
  * [UI_ABEND](#ui_abend)
  * [UI_DEF_PROG_MODE](#ui_def_prog_mode)
* [UI Functions - State](#ui-functions---state)
  * [UI_SUB_SURFACE_STR](#ui_sub_surface_str)
* [UI Functions - Capabilities](#ui-functions---capabilities)
  * [UI_GET_BACKEND](#ui_get_backend)
  * [UI_GET_CAPS](#ui_get_caps)
* [UI Functions - Mice](#ui-functions---mice)
  * [UI_MICE_ENABLE](#ui_mice_enable)
  * [UI_MOUSEMASK](#ui_mousemask)
* [UI Functions - Cursor](#ui-functions---cursor)
  * [UI_CURSOR_ENABLE](#ui_cursor_enable)
  * [UI_CURS_SET](#ui_curs_set)
* [UI Functions - Navigation](#ui-functions---navigation)
  * [UI_CURSOR_MOVE](#ui_cursor_move)
  * [UI_GETMAXX](#ui_getmaxx)
  * [UI_GETMAXY](#ui_getmaxy)
  * [UI_GETMAXYX](#ui_getmaxyx)
  * [UI_GET_SCREEN_SIZE](#ui_get_screen_size)
  * [UI_GETYX](#ui_getyx)
  * [UI_WMOVE](#ui_wmove)
* [UI Functions - Window State](#ui-functions---window-state)
  * [UI_IDCOK](#ui_idcok)
  * [UI_IDLOK](#ui_idlok)
  * [UI_KEYPAD](#ui_keypad)
  * [UI_SCROLLOK](#ui_scrollok)
  * [UI_SETSCRREG](#ui_setscrreg)
* [UI Functions - Window Manipulation](#ui-functions---window-manipulation)
  * [UI_BKGD](#ui_bkgd)
  * [UI_BKGRND](#ui_bkgrnd)
  * [UI_BKGDSET](#ui_bkgdset)
  * [UI_BKGRNDSET](#ui_bkgrndset)
  * [UI_CLEAR](#ui_clear)
  * [UI_ERASE](#ui_erase)
  * [UI_WCLEAR](#ui_wclear)
  * [UI_WERASE](#ui_werase)
* [UI Functions - Display Management](#ui-functions---display-management)
  * [UI_DO_UPDATE](#ui_do_update)
  * [UI_PREFRESH](#ui_prefresh)
  * [UI_RENDER](#ui_render)
  * [UI_WNOUTREFRESH](#ui_wnoutrefresh)
  * [UI_WSCRL](#ui_wscrl)
* [UI Functions - Input](#ui-functions---input)
  * [UI_GETCH](#ui_getch)
  * [UI_GETEVENT](#ui_getevent)
  * [UI_GET_EVENT_NO_MOUSE](#ui_get_event_no_mouse)
* [UI Functions - Complex Characters](#ui-functions---complex-characters)
  * [UI_GETCCHAR](#ui_getcchar)
  * [UI_SETCCHAR](#ui_setcchar)
* [UI Functions - Conversion](#ui-functions---conversion)
  * [UI_MBC_TO_WC](#ui_mbc_to_wc)
  * [UI_MBSTR_TO_CELLSTR](#ui_mbstr_to_cellstr)
  * [UI_MBSTR_TO_WCSTR](#ui_mbstr_to_wcstr)
  * [UI_RGB_TO_XTERM256_IDX](#ui_rgb_to_xterm256_idx)
  * [UI_UNICODE_TO_UTF8_GCLUSTER](#ui_unicode_to_utf8_gcluster)
  * [UI_XTERM256_IDX_TO_RGB](#ui_xterm256_idx_to_rgb)
* [UI Functions - Colors and Glyphs](#ui-functions---colors-and-glyphs)
  * [UI_ADD_PAIR](#ui_add_pair)
  * [UI_APPLY_GAMMA](#ui_apply_gamma)
  * [UI_CELL_FROM_UCP](#ui_cell_from_ucp)
  * [UI_CHG_PAIR](#ui_chg_pair)
  * [UI_CHG_COLOR](#ui_chg_color)
  * [UI_COLOR_CONTENT](#ui_color_content)
  * [UI_COLOR_FROM_RGB](#ui_color_from_rgb)
  * [UI_GET_COLOR](#ui_get_color)
  * [UI_HEX_TO_RGB](#ui_hex_to_rgb)
  * [UI_INIT_COLOR](#ui_init_color)
  * [UI_INIT_PAIR](#ui_init_pair)
  * [UI_PAIR_CONTENT](#ui_pair_content)
  * [UI_PAIR_FROM_HEX](#ui_pair_from_hex)
* [UI Functions - Miscelaneous](#ui-functions---miscelaneous)
  * [UI_ACTION_DISPOSITION](#ui_action_disposition)
  * [UI_ANSWER_YN](#ui_answer_yn)
  * [UI_DISPLAY_ERROR](#ui_display_error)
  * [UI_DISPLAY_IMAGE](#ui_display_image)
  * [UI_FAST_EXIT](#ui_fast_exit)
  * [UI_ISO8601_TIMESTAMP](#ui_iso8601_timestamp)
  * [UI_OPEN_LOG](#ui_open_log)
  * [UI_PARSE_ANSI](#ui_parse_ansi)
  * [UI_PERROR](#ui_perror)
  * [UI_VISUAL_DESTROY](#ui_visual_destroy)
* [UI Functions - INTERNAL](#ui-functions---internal)
  * [MK_CHIMERA](#mk_chimera)
  * [UI_CURSOR_YX](#ui_cursor_yx)
  * [UI_GET_NCCELL](#ui_get_nccell)
  * [UI_GET_PLANE_IDX](#ui_get_plane_idx)
  * [UI_NCPLANE_CLICKED](#ui_ncplane_clicked)
  * [UI_SET_NCCELL](#ui_set_nccell)
* [UI Functions - DEPRECATED](#ui-functions---deprecated)
  * [UI_NCURSES_GET_SCREEN](#ui_ncurses_get_screen)
  * [UI_NCURSES_GET_PANEL](#ui_ncurses_get_panel)
  * [UI_NCURSES_SURFACE_GET_WIN](#ui_ncurses_surface_get_win)
* [UI Functions - DEPRECATIONS END](#ui-functions---deprecations-end)

<!-- mtoc-end -->

## Introduction

The UAL_UI provides a Uniform Abstraction Layer that allows interactive programs to choose from multiple user interface backends without changing the program code. Currently, the UAL_UI supports NCurses and Notcurses, which are both terminal-based user interface libraries. In the future, additional backends may be added to support graphical user interfaces, such as GTK or Qt.

The UAL_UI uses NCurses-style function names, with "ui_" prepended. The
abstraction layer provides NCurses-style functionality while obscuring the more
complicated details of the underlying implementation. This allows developers to
write portable code that works in an identical manner across different user
interface backends.

The programmer can use ASCII text, UTF-8 encoded text, Unicode Code Points, or
ANSI SGR (Select Graphic Rendition) escape sequences, which the UAL_UI will transform into NCurses complex character strings or Notcurses extended grapheme clusters. The UAL_UI provides extremely advanced input handling capabilities, returning a data structure that contains chyron zone, surface, and window identification for mouse events, as well as character and keypress information for keyboard events.

## The API Reference

This Reference is intended to provide technical information for application programmers using the UAL_UI, as well as developers contributing code to it. Application programmers will find the function reference indispensable for writing complex code. The data structures used by the UAL_UI are also described in detail, but the application programmer should not need to access the members of these structures directly, as that could break compatibility with different backend UI libraries. Instead, the application programmer should use the UAL_UI API functions provided.

If you are a developer who is contributing code to the UAL_UI, the data structure documentation may be helpful, but most of the information needed will also be in the UAL_UI header files.

Until this document is complete, you may find it useful to refer to the source, which is located in the ui directory of the source tree. The UAL_UI source code is heavily commented, thus serving as comprehensive documentation. It may not be organized as effectively as this document, but it will provide far more depth.

## Internal Data Structures

The UAL_UI uses separate data structures for each underlying UI library. The UAL_UI application programmer should not access the members of these structures directly, as that could break compatibility with different backend UI libraries. Instead, the UAL_UI programmer should use the UAL_UI API functions provided.

### UiCaps (Capabilities)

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

### UiConfig (Configuration)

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

### UiRuntime (Top level data structure)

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

#### NotCurses UiSurfaceMeta Structure (Internal)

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

### INTERNAL_SUB_SURFACE_LIST (Internal)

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
```

A UAL_UI programmer may use sub-surfaces S[1-6] as defined in the USER_DEFINED_SUB_SURFACES_LIST macro in ui/ui_user_defined.h. The UAL_UI
programmer may also edit the USER_DEFINED_SUB_SURFACE_LIST macro to define their
own sub_surface identifiers. The identifiers must be unique within the list, and must not conflict with the existing SUB_SURFACE_LIST identifiers, BOX, WIN, WIN2, LNNO, CMDLN, PAD, and VIEWPORT. SUB_SFC_MAX is automatically updated to reflect the total number of sub-surfaces, including user-defined sub-surfaces.

### USER_DEFINED_SUB_SURFACE_LIST (External)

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

### MODIFIED USER_DEFINED_SUB_SURFACE_LIST (External)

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

### UiSurface Structure (Internal)

#### NCurses UiSurface Structure (Internal)

```c
struct UiSurface {
    union {
        struct {    // DEPRECATED - will probably be removed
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

### UiCell Structure (Internal)

The following structures define the UiCell data type, which is a typedef for cchar_t in NCurses and nccell in Notcurses. The UiCell structure contains a union of different representations of a character, including a Unicode code point, an extended grapheme cluster, and an array of bytes. It also contains attributes and color information for the character.

NOTE: The Notcurses UiCell represents only part of the nccell structure. For
multi-byte sequences longer than 4 bytes Notcurses stores the additional bytes
into a linked memory pool of extensions. This linkage is established by the gcluster_backstop member of the UiCell structure. The UAL_UI programmer need not worry about this, as the UAL_UI provides a consistent interface for both backend UI libraries.

#### NCurses UiCell Structure (Internal)

```c
struct UiCell {
    uint32_t cc;
    attr_t attrs;
    uint16_t pair;
};
```

#### Notcurses UiCell Structure (Internal)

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

## Display Functions

### Displayable Data Types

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

NOTE: The NCurses chtype is deprecated and not supported by the UAL_UI. The UAL_UI programmer should use the UiCell data type instead. The UAL_UI provides functions for displaying complex characters using the UiCell data type, which is compatible with both NCurses and Notcurses.

### UI Display Functions - Naming Convention

The UAL_UI uses the NCurses naming convention for display functions because it is widely known and used by developers. The taxonomy of NCurses display functions is easy to understood and remember.

The NCurses library provides a some display functions that are not available in Notcurses, such as ui_add_wchstr() and ui_mvwadd_wchnstr(). These are useful functionss, so we have implemented Notcurses versions in the UAL_UI.

```
Examples:

    mvwaddch()
          ch   character to add

    mvwaddnstr()
          n...   at most n characters
           str   string
```

### UI Display Function Names - Decoding

```
    mvwadd_wchnstr()
    mv.... .......   move the cursor to the specified position before display
    ..w... .......   destination window or plane
    ...add .......   action
    ...... wch....   wide character cchar_t
    ...... ...n...   at most n characters
    ...... ....str   string
```

### UI Display Functions - Parameterization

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

---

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

## Display Functions (char)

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

## Display Functions - Text String

### UI_DISPLAY_TEXT (char *)

```
Display a text string at a specific position in a surface window,
filling the remaining space with spaces if the string is shorter than m

    s - surface to modify
    w - window index within the surface
    y - y-coordinate (row) to display the text
    x - x-coordinate (column) to display the text
  str - text string to display
    m - number of characters to display, padding with spaces if necessary

 0 on success, -1 on error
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

---

## UI_DISPLAY (char *)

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

---

## Display Functions (chtype)

### UI_ADDCH (chtype)
### UI_WADDCH (chtype)
### UI_MVWADDCH (chtype)

The NCurses chtype is deprecated. The UAL_UI programmer should use the UiCell data type instead. The UAL_UI provides functions for displaying complex characters using the UiCell data type, which is compatible with both NCurses and Notcurses.

---

## Display Functions - ASCII Text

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

## Display Functions - Wide Character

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

## Display Functions - Cells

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

### UI_WADD_WCHSTR (UiCell *)

```c
int ui_wadd_wchstr(UiSurface *s, ss_t w, const UiCell *cell)
```

```
Display a complex character string in a surface window

        s - surface to modify
        w - window index within the surface
cmplx_buf - complex character string (array of UiCell) to display

Rreturn 0 on success, -1 on error
```

### UI_WADD_WCHNSTR (UiCell *)

```c
int ui_wadd_wchnstr(UiSurface *s, ss_t w, const UiCell *cell, uint m)
```

```
Display a complex character string in a surface window, with a maximum length

        s - surface to modify
        w - window index within the surface
cmplx_buf - complex character string (array of UiCell) to display
        n - maximum number of complex characters to display from the complex
            character string

Rreturn 0 on success, -1 on error
```

### UI_MVWADD_WCHSTR (UiCell *)

```c
int ui_mvwadd_wchstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell)
```

```
Move to y, x, and display a complex character string at a specific position in a surface window
        s - surface to modify
        w - window index within the surface
        y - y-coordinate (row) to display the complex character string
        x - x-coordinate (column) to display the complex character string
cmplx_buf - complex character string (array of UiCell) to display

Return 0 on success, -1 on error
```


### UI_MVWADD_WCNHSTR (UiCell *)

```c
int ui_mvwadd_wchnstr(UiSurface *s, ss_t w, uint y, uint x, const UiCell *cell,
                      uint m)
```

```
Move to y, x, and display a complex character string at a specific position in a surface window
        s - surface to modify
        w - window index within the surface
        y - y-coordinate (row) to display the complex character string
        x - x-coordinate (column) to display the complex character string
cmplx_buf - complex character string (array of UiCell) to display
        n - maximum number of complex characters to display from the complex
            character string

Return 0 on success, -1 on error
```

---

## UI Functions - Borders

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
_Display the top border interrupted with a title

  box - Pointer to the window on which to display the title border
title - Title text to display

This function displays a title in the border at the top of the box. The title is displayed on the left side of the top border, with a vertical line is displayed on either side of the title. Use this function when you want to display a title.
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

## UI_Functions - Lifetime

### UI_CM_SURFACE_DESTROY

```c
int ui_cm_surface_destroy(UiSurface *sfc)
```

```
Destroy the most recently created surface

Rreturn 0 on success, -1 if no surfaces exist

This function destroys the most recently created surface and decrements the surface pointer. It should be called when a surface is no longer needed to free up resources. If there are no surfaces to destroy, it returns -1. @note The difference between this function and ui_surface_destroy() is that this function destroys the surface pointed to by the surface pointer (sfc_ptr) and decrements the surface pointer after destroying the surface.
```

### UI_DESTROY_CURSES

```c
void ui_destroy_curses()
```

```
Destroy the curses UI and restore the terminal to its original state.

This function checks if either ncurses or notcurses is open. If so, it shuts down the UI, restores the terminal settings, and resets signal handling to default.
```

### UI_ENDWIN

```c
void ui_endwin() 
```

### UI_INIT

```c
struct UiRuntime *ui_init(const UiConfig *cfg, SIO *sio) 
```

```
Initialize the UI runtime with the given configuration and SIO

cfg - pointer to a UiConfig structure containing the configuration settings
sio - pointer to an SIO structure for input/output operations

Return A pointer to the initialized UiRuntime structure, or NULL on failure
```

### UI_INITIALIZE_SIO

```c
void ui_initialize_sio(SIO *sio)
```

```
Initialize the SIO structure and set up color pairs and UiCells

sio - pointer to the Shared Internal Objects structure containing color settings
and other shared objects

The SIO is a global structure that holds various objects and settings used throughout the UAL_UI library.

This function initializes the SIO structure, sets up gamma correction values,
initializes the color palette, and creates standardized color pairs and UiCells for
various UI elements. It ensures that the UI is ready for rendering with the specified
color settings.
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

### UI_SURFACE_NEW

```c
UiSurface *ui_surface_new(ss_t w, UiSurface *parent, ss_t p, uint lines, uint cols, uint y, uint x) 
```

```
Create a new UI surface with the specified parameters

     w - index of the window within the surface
parent - pointer to the parent UiSurface, or NULL for a top-level surface
     p - index of the parent window to derive from, if applicable
 lines - number of lines (rows) for the new surface
  cols - number of columns for the new surface
     y - y-coordinate (row) for the new surface's position
     x - x-coordinate (column) for the new surface's position

Return A pointer to the newly created UiSurface, or NULL on failure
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

### UI_SURFACE_RESIZE

```c
int ui_surface_resize(UiSurface *s, ss_t w, uint lines, uint cols)
```

```
Resize a UiSurface to new dimensions

    s - pointer to the UiSurface to be resized
    w - index of the window within the surface to be resized
lines - new number of lines (rows) for the surface
 cols - new number of columns for the surface

Rreturn 0 on success, or -1 on failure
```

### UI_SURFACE_HIDE

```c
int ui_surface_hide(UiSurface *s, ss_t w) 
```

```
Hide a UiSurface, making it invisible on the screen

s - pointer to the UiSurface to be hidden
w - index of the window within the surface to be hidden

Return 0 on success, or -1 on failure
```

### UI_SURFACE_MOVE

```c
int ui_surface_move(UiSurface *s, ss_t w, uint y, uint x) 
```

```
Move a UiSurface to a new position on the screen.

s - pointer to the UiSurface to be moved
w - index of the window within the surface to be moved
y - new y-coordinate (row) for the surface's position
x - new x-coordinate (column) for the surface's position

Rreturn 0 on success, or -1 on failure
```

### UI_SURFACE_SHOW

```c
int ui_surface_show(UiSurface *s, ss_t w) 
```

```
Show a UiSurface, making it visible on the screen

s - pointer to the UiSurface to be shown
w - index of the window within the surface to be shown

Rreturn 0 on success, or -1 on failure
```

### UI_TOP_SURFACE

```c
int ui_top_surface(UiSurface *s, ss_t w) 
```

```
Bring a UiSurface to the top of the surface stack, making it the active surface

s - pointer to the UiSurface to be brought to the top.
w - index of the window within the surface to be brought to the top.

Return 0 on success, or -1 on failure.
```

### UI_RESTORE_WINS

```c
void ui_restore_wins() 
```

```
Restore the state of all windows in the UI

This function refreshes the standard screen and all surface windows, ensuring that their contents are displayed correctly.
```

### UI_RESUME

```c
int ui_resume() 
```

```
Resume the UI, restoring the previous program state and updating the
display

Return 0 on success, or -1 on failure
```

### UI_SUSPEND

```c
int ui_suspend() 
```

```
Suspend the UI, saving the current program state and ending the
window session

Return 0 on success, or -1 on failure
```

### UI_SHUTDOWN
```c
void ui_shutdown() 
```

```
Shutdown the UI runtime, cleaning up resources and freeing memory
```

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

### UI_DEF_PROG_MODE

```c
void ui_def_prog_mode()
```

```
Define the program mode for the UI, saving the current terminal state
```

---

## UI Functions - State

### UI_SUB_SURFACE_STR

```c
const char *ui_sub_surface_str(ss_t w)
```

```
Get string representation of a sub-surface

w - sub-surface index (ss_t)

Return String representation of the sub-surface type 
```

---

## UI Functions - Capabilities

### UI_GET_BACKEND

```c
UiBackend ui_get_backend() 
```

```
Get the UI backend type

Return The UI backend type, which may be UI_BACKEND_NCURSES, UI_BACKEND_NOTCURSES, or some other back-end type
```

### UI_GET_CAPS

```c
void ui_get_caps(UiCaps *caps) 
```

```
Get the UI backend capabilities

caps - pointer to a UiCaps structure to be filled with the backend capabilities
```

---

## UI Functions - Mice

### UI_MICE_ENABLE

```c
int ui_mice_enable(int mask)
```

```
Enable or disable mouse support

mask Mouse event mask (0 to disable, non-zero to enable)

Return 0 on success, -1 if UI is not initialized
```

### UI_MOUSEMASK

```c
int ui_mousemask(int mask)
```

```
Enable or disable mouse support

mask - mouse event mask

Return 0 on success, -1 if UI is not initialized

example: ui_mousemask(UIKEY_BUTTON1_CLICKED | UIKEY_BUTTON2_CLICKED | UIKEY_BUTTON3_CLICKED);
```

---

## UI Functions - Cursor

### UI_CURSOR_ENABLE

```c
int ui_cursor_enable_yx(UiSurface *s, ss_t w, uint y, uint x, bool visible)
```

```
Enable or disable the cursor at a specific position within a UiSurface
      s - pointer to the UiSurface where the cursor will be enabled or
          disabled
      w - index of the window within the surface where the cursor will be enabled
          or disabled
      y - y-coordinate (row) for the cursor's position
      x - x-coordinate (column) for the cursor's position
visible - boolean value indicating whether to make the cursor visible (true)
          or invisible (false)

Return 0 on success, or -1 on failure
```

### UI_CURS_SET

```c
int ui_curs_set(int visibility) 
```

```
Set the visibility of the cursor
visibility - integer value indicating the desired cursor visibility:
                   0 - Invisible
                   1 - Visible
                   2 - Very visible (e.g., block cursor)
Return 0 on success, or -1 on failure

```

---

## UI Functions - Navigation

### UI_CURSOR_MOVE

```c
int ui_cursor_move(UiSurface *s, ss_t w, uint y, uint x) 
```

```
Move the cursor to a specified position within a UiSurface

s - pointer to the UiSurface where the cursor will be moved
w - index of the window within the surface where the cursor will be moved
y - new y-coordinate (row) for the cursor's position
x - new x-coordinate (column) for the cursor's position

Rreturn 0 on success, or -1 on failure
```

### UI_GETMAXX

```c
int ui_getmaxx(UiSurface *s, ss_t w)
```

```
Get the maximum number of columns of a window within a UiSurface

s - pointer to the UiSurface for which to retrieve the maximum number of
    columns
w - index of the window within the surface for which to retrieve the maximum number of
    columns

Return maximum number of columns in the specified window or -1 on failure
```

### UI_GETMAXY

```c
int ui_getmaxy(UiSurface *s, ss_t w)
```

```
Get the maximum number of rows of a window within a UiSurface

s - pointer to the UiSurface for which to retrieve the maximum number of
    rows
w - index of the window within the surface for which to retrieve the maximum number of
    rows

Return maximum number of rows in the specified window or -1 on failure
```

### UI_GETMAXYX

```c
void ui_getmaxyx(UiSurface *s, ss_t w, uint *lines, uint *cols) 
```

```
Get the maximum dimensions of a UiSurface

    s - pointer to the UiSurface for which to retrieve the maximum dimensions
    w - index of the window within the surface for which to retrieve the maximum
        dimensions
lines - pointer to a uint variable where the maximum number of lines (rows)
        will be stored
 cols - pointer to a uint variable where the maximum number of columns will
        be stored
```

### UI_GET_SCREEN_SIZE

```c
void ui_get_screen_size(uint *lines, uint *cols)
```

```
Get the current screen size (number of lines and columns)

lines pointer to a uint variable where the number of lines (rows) will be stored
 cols pointer to a uint variable where the number of columns will be stored
```

### UI_GETYX

```c
void ui_getyx(UiSurface *s, ss_t w, uint *lines, uint *cols)
```

```
Get the current cursor position (y, x) of a UiSurface

    s - pointer to the UiSurface for which to retrieve the cursor position
    w - index of the window within the surface for which to retrieve the cursor position
lines - pointer to a uint variable where the current line (row) will be stored
 cols - pointer to a uint variable where the current column will be stored
```

### UI_WMOVE

```c
int ui_wmove(UiSurface *s, ss_t w, uint y, uint x)
```

```
Move the cursor to a specified position within a UiSurface.
s Pointer to the UiSurface where the cursor will be moved.
w The index of the window within the surface where the cursor will be moved.
y The new y-coordinate (row) for the cursor's position.
x The new x-coordinate (column) for the cursor's position.
 * @return 0 on success, or -1 on failure.

```

---

## UI Functions - Window State

### UI_IDCOK

```c
int ui_idcok(UiSurface *s, ss_t w, bool enable) 
```
```
Enable or disable the use of the insert/delete character capabilities for a UiSurface
s Pointer to the UiSurface for which to enable or disable the insert/delete character capabilities

     w - index of the window within the surface for which to enable or disable the insert/delete character capabilities
enable - boolean value indicating whether to enable (true) or disable (false) the insert/delete character capabilities

Return 0 on success, or -1 on failure
```

### UI_IDLOK

```c
int ui_idlok(UiSurface *s, ss_t w, bool enable) 
```

```
Enable or disable the use of the insert/delete line capabilities for a UiSurface
     s - pointer to the UiSurface for which to enable or disable the
insert/delete line capabilities
     w - index of the window within the surface for which to enable or disable the insert/delete line capabilities
enable - boolean value indicating whether to enable (true) or disable (false) the insert/delete line capabilities

Return 0 on success, or -1 on failure
 */
```

### UI_KEYPAD

```c
int ui_keypad(UiSurface *s, ss_t w, bool enable) 
```

```
Enable or disable the keypad for a UiSurface

     s - pointer to the UiSurface for which to enable or disable the keypad
     w - index of the window within the surface for which to enable or disable the keypad
enable - boolean value indicating whether to enable (true) or disable (false) the keypad

 * @return 0 on success, or -1 on failure
```

### UI_SCROLLOK

```c
int ui_scrollok(UiSurface *s, ss_t w, bool enable) 
```

```
Enable or disable scrolling for a UiSurface

     s - pointer to the UiSurface for which to enable or disable scrolling
     w - index of the window within the surface for which to enable or disable scrolling
enable - boolean value indicating whether to enable (true) or disable (false) scrolling

Return 0 on success, or -1 on failure
```

### UI_SETSCRREG

```c
int ui_setscrreg(UiSurface *s, ss_t w, uint top, uint bottom) 
```

```
Set the scrolling region for a UiSurface
     s - pointer to the UiSurface for which to set the scrolling region
     w - index of the window within the surface for which to set the scrolling region
   top - top line of the scrolling region (0-based)
bottom - bottom line of the scrolling region (0-based)

Return 0 on success, or -1 on failure
```

---

## UI Functions - Window Manipulation

### UI_BKGD

```c
int ui_bkgd(UiSurface *s, ss_t w, const UiCell *cell) 
```

```
Set the background of a specific window within a UiSurface

   s - pointer to the UiSurface containing the window
   w - index of the window within the surface for which to set the background
cell -  pointer to a UiCell structure representing the desired background attributes

Return 0 on success, or -1 on failure

Same as ui_bkgrnd(), but this function is deprecated and may be removed in future versions of the UAL_UI library. Use ui_bkgrnd() instead.
```

### UI_BKGRND

```c
int ui_bkgrnd(UiSurface *s, ss_t w, const UiCell *cell) 
```

```
Set the background of a specific window within a UiSurface

   s - pointer to the UiSurface containing the window
   w - index of the window within the surface for which to set the background
cell -  pointer to a UiCell structure representing the desired background attributes

Return 0 on success, or -1 on failure
```

### UI_BKGDSET

```c
int ui_bkgdset(UiSurface *s, ss_t w, const UiCell *cell)
```

```
Set the background for new content to be written to a specific window within a UiSurface

   s - pointer to the UiSurface containing the window
   w - The index of the window within the surface for which to set the background
       for new content
cell - pointer to a UiCell structure representing the desired background attributes for new content

Return 0 on success, or -1 on failure

Same as ui_bkgrndset(), but this function is deprecated and may be removed in future versions of the UAL_UI library. Use ui_bkgrndset() instead.
```

### UI_BKGRNDSET

```c
int ui_bkgrndset(UiSurface *s, ss_t w, const UiCell *cell)
```

```
Set the background for new content to be written to a specific window within a UiSurface

   s - pointer to the UiSurface containing the window
   w - The index of the window within the surface for which to set the background
       for new content
cell - pointer to a UiCell structure representing the desired background attributes for new content

Return 0 on success, or -1 on failure
```

### UI_CLEAR

```c
int ui_clear()
```

```
Clear the entire screen

Return 0 on success, or -1 on failure

CAUTION: May cause flickering. Use sparingly.
This function may send a clear_screen command to the terminal, which will result in an anoying flickering in your application. It is better to use ui_wclear to clear a specific window or ui_erase().
```

### UI_ERASE

```c
int ui_erase()
```

```
Fill the screen with spaces, but leave the styles / attributes and colors in place.

Return 0 on success, or -1 on failure.
```

### UI_WCLEAR

```c
int ui_wclear(UiSurface *s, ss_t w) 
```

```
Clear the contents of a specific window within a UiSurface

s - pointer to the UiSurface containing the window to be cleared
w - index of the window within the surface to be cleared

Return 0 on success, or -1 on failure

CAUTION: May cause flickering. Use sparingly.
This function forces clearing the specified window of all content, which may
result in flickering.
In most instances, it is better to use ui_werase().
```

### UI_WERASE

```c
int ui_werase(UiSurface *s, ss_t w)
```

```
Fill the window with spaces, but leave the styles / attributes and colors in place.

s - pointer to the UiSurface to be erased, or NULL to erase all surfaces
w - index of the window within the surface to be erased, or ALLWINS to erase all 
windows

Return 0 on success, or -1 on failure
```

---

## UI Functions - Display Management

### UI_DO_UPDATE

```c
int ui_doupdate() 
```

```
Refresh the display by updating the screen
```


```
End the window session and restore the terminal to its original state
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

### UI_RENDER

```c
void ui_render()
```

```
Render the UI, updating panels or planes and refreshing the disdplay as needed
```

### UI_WNOUTREFRESH

```c
int ui_wnoutrefresh(UiSurface *s, ss_t w)
```

```
Refresh a specific window within a UiSurface

s - pointer to the UiSurface containing the window to be refreshed
w - index of the window within the surface to be refreshed

Return 0 on success, or -1 on failure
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

---

## UI Functions - Input

### UI_GETCH

```c
int ui_getch()
```

```
Wait for a single input character

Return The UAL_UI key code
```

### UI_GETEVENT

```c
ui_get_event(UiSurface *s, ss_t w, UiChyron *chyron, UiEvent *ev, int timeout_ms) 
```

```
Wait for an input event on the specified surface and window

         s - surface to read from
         w - window index within the surface
    chyron - optional chyron for handling mouse clicks on it
        ev - output UiEvent structure
timeout_ms Timeout in milliseconds (-1 for blocking)

Return the UAL_UI key code, or -1 on error, or UIKEY_TIMEOUT on timeout

This function waits for an input event on the specified surface and window. It can handle keyboard input, mouse clicks, and other events. If a chyron is provided, it will also handle mouse clicks on the chyron labels. The function returns the UAL_UI key code corresponding to the event, or -1 on error, or UIKEY_TIMEOUT if the timeout is reached without any input.
```

### UI_GET_EVENT_NO_MOUSE

```c
int ui_get_event_no_mouse(UiSurface *s, ss_t w, UiEvent *ev) {
```

```
Wait for an input event on @p target (or stdscr if NULL) without mouse support

    ui - UI runtime context (unused — event comes from the window)
target - surface to read from, or NULL for stdscr
    ev - output UiEvent structure

Return 0 on success, -1 if @p ev is NULL
```

---

## UI Functions - Complex Characters

### UI_GETCCHAR

```c
int ui_getcchar(const UiCell *cell, wchar_t *wstr, attr_t *attrs, short *pair, const void *opts) {
```

```
Get the character and attributes from a UiCell

 cell - pointer to the UiCell from which to retrieve the character and attributes
 wstr - pointer to a wchar_t array where the retrieved character will be stored
attrs - pointer to an attr_t variable where the retrieved attributes will be stored
 pair - pointer to a short variable where the retrieved color pair will be stored
 opts - pointer to additional options (not used in this implementation)

Return 0 on success, or -1 on failure.
```

### UI_SETCCHAR

```c
int ui_setcchar(UiCell *cell, const wchar_t *wstr, const attr_t attrs, short pair, const void *opts) 
```

```
Set the character and attributes of a UiCell

 cell - pointer to the UiCell to be modified
 wstr - pointer to a wchar_t array containing the character to be set
attrs - attributes to be applied to the cell
 pair - color pair to be applied to the cell
 opts - pointer to additional options (not used in this implementation)

Return 0 on success, or -1 on failure
```

---

## UI Functions - Conversion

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

------------------------------------------------------

## UI Functions - Colors and Glyphs

### UI_ADD_PAIR

```c
int ui_add_pair(uint fg, uint bg) 
```

```
Add a new color pair to the UI, or retrieve the index of an existing pair

fg - foreground color index for the new color pair
bg - background color index for the new color pair

Return The index of the new or existing color pair, or EXIT_FAILURE on failure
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

### UI_CELL_FROM_UCP

```c
UiCell ui_cell_from_ucp(const wchar_t *ucp, const uint32_t *fg, const uint32_t *bg) 
```

```
Convert a Unicode code point to a curses UiCell with specified foreground and background colors

ucp - pointer to a wide character string containing the Unicode code point
 fg - pointer to a 32-bit integer representing the foreground color in hex format
 bg - pointer to a 32-bit integer representing the background color in hex format
      (eg., 0xRRGGBB)

Rreturn A UiCell structure representing the Unicode character with the specified colors
```

### UI_CHG_PAIR

```c
int ui_chg_pair(uint pair, uint fg, uint bg)
```

```
 Change the foreground and background colors of an existing color pair

pair - index of the color pair to be modified
  fg - new foreground color index for the color pair
  bg - new background color index for the color pair

Return 0 on success, or -1 on failure
```

### UI_CHG_COLOR

```c
int ui_chg_color(uint16_t color_idx, uint32_t *color) 
```

```
Change the RGB color value for a given color index

color_idx - index of the color in the curses color table to be changed
    color - pointer to a 32-bit unsigned integer representing the new RGB color
            value (0xRRGGBB)

Return 0 on success, or -1 on failure
```

### UI_COLOR_CONTENT

```c
int ui_color_content(uint color, uint *r, uint *g, uint *b)
```

```
Get the RGB color components for a given color index

color - index of the color in the curses color table
    r - pointer to a uint variable where the red component will be stored
    g - pointer to a uint variable where the green component will be stored
    b - pointer to a uint variable where the blue component will be stored

Return 0 on success, or -1 on failure
```

### UI_COLOR_FROM_RGB

```c
int ui_color_from_rgb(RGB *rgb)
```

```
Convert RGB to curses color index, adding new color if necessary

rgb - pointer to RGB struct with r, g, b values (0-255)

Return Color index in curses color table, or 0 on failure
```

### UI_GET_COLOR

```c
uint32_t ui_get_color(uint16_t color_idx)
```

```
Convert RGB to curses color index, adding new color if necessary

rgb - pointer to RGB struct with r, g, b values (0-255)

Return Color index in curses color table, or 0 on failure
```

### UI_HEX_TO_RGB

```c
RGB ui_hex_to_rgb(char *s)
```

```
Convert a hexadecimal color string to an RGB struct

s - string representing the color in hexadecimal format (eg., "#RRGGBB")

Return An RGB struct containing the red, green, and blue components
```

### UI_INIT_COLOR

```c
int ui_init_color(uint color, uint r, uint g, uint b) 
```

```
Initialize a color in the curses color table with specified RGB values

color The index of the color to be initialized
    r The red component of the color (0-255)
    g The green component of the color (0-255)
    b The blue component of the color (0-255)

Return 0 on success, or -1 on failure
```

### UI_INIT_PAIR

```c
int ui_init_pair(uint pair, uint fg, uint bg)
```

```
Get the foreground and background colors of a specified color pair

pair - index of the color pair to be queried
  fg - pointer to a uint variable where the foreground color index will be stored
  bg - pointer to a uint variable where the background color index will be stored

Return 0 on success, or -1 on failure
```

### UI_PAIR_CONTENT

```c
int ui_pair_content(uint pair, uint *fg, uint *bg) 
```

```
Get the foreground and background colors of a specified color pair

pair - index of the color pair to be queried
  fg - pointer to a uint variable where the foreground color index will be stored
  bg - pointer to a uint variable where the background color index will be stored

Return 0 on success, or -1 on failure
```

### UI_PAIR_FROM_HEX

```c
int ui_pair_from_hex(const char *fg, const char *bg) 
```

```
Convert HTML-style hex color strings to a curses color pair index

fg - foreground color in hex format (eg., "#RRGGBB")
bg - background color in hex format (eg., "#RRGGBB")

Return The curses color pair index corresponding to the given foreground and background colors
```

---

## UI Functions - Miscelaneous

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

### UI_DISPLAY_IMAGE

```c
void *ui_display_image(UiMultiMedia *mm, const char *image_file, int y, int x, int begy, int begx) 
```

```
Display an image in the UI

        mm - multimedia context
image_file - path to the image file to display
         y - y-coordinate (row) to display the image
         x - x-coordinate (column) to display the image
      begy - beginning y-coordinate for the image display area
      begx - beginning x-coordinate for the image display area

Return A pointer to the displayed image object, or NULL if not implemented
```

### UI_FAST_EXIT

```c
void ui_fast_exit(int ec)
```

```
Shutdown as quickly as possible and exit the program with the specified exit code

ec - exit code to pass to exit()

This function is handy for Valgrind and other memory leak detection tools. Useful in situations where the state of the program is such that the normal shutdown process would not succeed.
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

### UI_VISUAL_DESTROY

```c
void ui_visual_destroy(UiMultiMedia *mm)
```

```
Destroy the multimedia context

mm - multimedia context to destroy
```

---

## UI Functions - INTERNAL

These functions are intended for internal use within the UAL_UI library. They
are not compatible with other user interface back-ends and may be removed or
changed in future versions of the UAL_UI library. They are included for
completeness, to provide insight into the internal workings of the UAL_UI
library, and to facilitate debugging and development of the library.

### MK_CHIMERA

```c
int mk_chimera(UiCell *cell, char c)
```

```
Create a cell with specified character, using background cell style
and channels

cell - pointer to UiCell
   c - character

Return 0 on success, -1 on error

NOTE: This is not a UAL_UI function and it only works with Noturses.
It is of little use, but it solved a problem for me once, so I put it in here. 
You probably will not need it, but if you do, use #ifdef NOTCURSES_UI to prevent compilation errors.
```

### UI_CURSOR_YX

```c
void ui_cursor_yx(int *y, int *x)
```

```
Get the current cursor position within a window of a UI surface

s - pointer to the UiSurface containing the window
w - index of the window within the surface
y - pointer to an unsigned integer to store the y-coordinate of the cursor
x - pointer to an unsigned integer to store the x-coordinate of the cursor
```

### UI_GET_NCCELL

```c
int ui_get_nccell(UiSurface *sfc, ss_t w, const UiCell *cell, wchar_t *wstr, UiStyle *style, short *pair)
```

```
Get the properties of a cell at the current cursor position in a window of a UI surface

  sfc - pointer to the UiSurface containing the window
    w - index of the window within the surface
 cell - pointer to a UiCell structure to store the cell properties
 wstr - pointer to a wide character string to store the cell's character(s)
style - pointer to a UiStyle variable to store the cell's style attributes
 pair - pointer to a short variable to store the color pair index of the cell

Return 0 on success, -1 on failure

This function retrieves the properties of a cell at the current cursor position
in a window of a UI surface It fills in the provided UiCell structure with
the cell's properties, including its character(s), style attributes, and
color pair index If any of the input pointers are NULL, it returns -1
```

### UI_GET_PLANE_IDX

```c
uint ui_get_plane_idx(UiSurface *s, struct ncplane *plane)
```

```
Get the index of a given ncplane in the UiSurface's plane array
    s - UiSurface containing the planes
plane - ncplane to find

Return The index of the plane in the UiSurface's mplane array, or -1 if not found
```

### UI_NCPLANE_CLICKED

```c
NcPlane *ui_ncplane_clicked(UiSurface *s, ss_t w, ncinput *ni)
```

```
Determine which ncplane was clicked based on the mouse event coordinates

 s - UiSurface containing the planes
 w - index of the plane to check for clicks
ni - NotCurses input event containing mouse coordinates

Return The ncplane that was clicked, or NULL if no plane was clicked
```

### UI_SET_NCCELL

```c
int ui_set_nccell(UiSurface *sfc, ss_t w, UiCell *cell, const wchar_t *wstr, const UiStyle style, short pair)
```

```
Set the properties of a cell at the current cursor position in a window of a UI surface

  sfc - pointer to the UiSurface containing the window
    w - index of the window within the surface
 cell - pointer to a UiCell structure representing the cell properties to set
 wstr - pointer to a wide character string representing the character(s) to set in
        the  cell
style - style attributes to set for the cell
 pair - color pair index to set for the cell

Return 0 on success, -1 on failure

This function sets the properties of a cell at the current cursor position
in a window of a UI surface It updates the specified UiCell structure with
the provided character(s), style attributes, and color pair index If any
of the input pointers are NULL, it returns -1.
```

---

## UI Functions - DEPRECATED

WARNING: These legacy functions are deprecated and may be removed in future
versions of the UAL_UI library. Using these functions is not recommended, as
they are only compatible with the NCurses back-end.

### UI_NCURSES_GET_SCREEN

```c
SCREEN *ui_ncurses_get_screen()
```

```
Get the current SCREEN pointer used by the UAL_UI
```

### UI_NCURSES_GET_PANEL

```c
PANEL *ui_ncurses_surface_get_panel()
```

```
Get the current PANEL pointer for a specific window within a UiSurface

s - pointer to the UiSurface containing the window
w - index of the window within the surface for which to retrieve the PANEL pointer

Return The PANEL pointer for the specified window, or NULL if the UiSurface is NULL
```

### UI_NCURSES_SURFACE_GET_WIN

```c
WINDOW *ui_ncurses_surface_get_win(const UiSurface *s, ss_t w)
```

```
Get the current FILE pointer for the TTY used by the UI

Return The FILE pointer for the TTY if the UI is initialized, or NULL if the UI is not initialized
```

## UI Functions - DEPRECATIONS END
---

```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
