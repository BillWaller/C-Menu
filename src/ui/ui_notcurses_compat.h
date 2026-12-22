/*  ui_notcurses_compat.h
    UAL_UI Notcurses backend internal header
    Copyright © Bill Waller 2025, 2026
    MIT_LICENSE
    billxwaller@gmail.com
 */

#pragma once
#ifdef __cplusplus
extern "C" {
#endif

/** @file ui_notcurses_compat.h
   @ingroup ui_notcurses
   @brief Non-portable escape hatch for the NotCurses backend.

   @warning Including this header couples application code to the NotCurses
   backend.  Use only when NotCurses-specific functionality is required and
   portability to other backends (e.g., NCurses) is not needed.  These
   functions are intentionally not declared in ui_backend.h.
*/

#include "../include/ui_backend.h"
#include <notcurses/notcurses.h>

/** @brief Return the raw @c struct notcurses* underlying a UiContext.
   @param ctx The UiContext to inspect.
   @return The notcurses pointer, or NULL if @p ctx is NULL.
 */
struct notcurses *ui_notcurses_get_nc();

/** @brief Return the raw @c struct ncplane* underlying a UiSurface.
   @param s The UiSurface to inspect.
   @param w The width of the plane to return.  If the surface has multiple
            planes, this parameter selects which one to return.  If the
            surface has fewer than @p w planes, NULL is returned.
   @return The ncplane pointer, or NULL if @p s is NULL or if @p w is out of
           bounds.
 */
struct ncplane *ui_notcurses_surface_get_plane(const UiSurface *s, ss_t w);

#ifdef __cplusplus
}
#endif
