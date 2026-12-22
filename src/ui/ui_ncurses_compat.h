/*  ui_ncurses_compat.h
    UAL_UI Ncurses backend compatibility layer
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
 */

#pragma once
#ifdef __cplusplus
extern "C" {
#endif

/** @file ui_ncurses_compat.h
   @ingroup ui_ncurses
   @brief Non-portable escape hatch for the NCurses backend.

   @warning Including this header couples application code to the NCurses
   backend.  Use only when NCurses-specific functionality is required and
   portability to other backends (e.g., NotCurses) is not needed.  These
   functions are intentionally not declared in ui_backend.h.
*/

#include "ui_backend.h"
#include <ncursesw/ncurses.h>
#include <ncursesw/panel.h>

// Either of the following two structs can be used to represent a character with
// attributes and color information. The ui_cchar struct is compatible with the
// NCurses cchar_t type, while the ui_xchar struct is a custom implementation
// that uses 4-byte integers for attributes and color information.

// UiCchar ui_cchar_str[4096];
// UiXchar ui_xchar_str[4096];

/** @brief Return the raw NCurses @c WINDOW* underlying a surface.
   @param s The UiSurface to inspect.
   @param w UiSurface window
   @return The WINDOW pointer, or NULL if @p s is NULL.
*/
WINDOW *ui_ncurses_surface_get_win(const UiSurface *s, ss_t w);

/** @brief Return the raw NCurses @c PANEL* underlying a surface.
   @param s The UiSurface to inspect.
   @param w UiSurface window
   @return The PANEL pointer, or NULL if @p s is NULL.
*/
PANEL *ui_ncurses_surface_get_panel(const UiSurface *s, ss_t w);

#ifdef __cplusplus
}
#endif
