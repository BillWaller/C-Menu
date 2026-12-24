/* ui_common.c
   UI_UAL Common backend functions
   Copyright © Bill Waller 2025, 2026
   MIT License
   billxwaller@gmail.com
 */
#include "cm.h"
#include "ui_backend.h"
#include <fcntl.h>
#include <iso646.h>
#include <math.h>
#ifdef NCURSES_UI
#include "ui_ncurses_internal.h"
#include <ncursesw/ncurses.h>
#include <ncursesw/panel.h>
#endif
#ifdef NOTCURSES_UI
#include "ui_notcurses_internal.h"
#include <notcurses/notcurses.h>
#endif
#include <poll.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>
/** defgroup conversion Conversion Functions
 * @brief Functions for converting between multibyte and wide character strings
 */
/** @defgroup window_support Window Supprort
 * @brief Functions for managing UI windows and surfaces
 */
/** @defgroup UiChyron Chyron functions
 * @brief Functions for managing chyron structures and their associated keys
 */
/** @defgroup color_management Color Management
 * @brief Functions for managing colors and color conversions
 */
/** @defgroup error_handling Error Handling
    @brief Display Error messages
 */
/** @defgroup logging Logging functions
 * @brief Functions for logging messages to a log file
 */
/** defgroup formatting Formatting functions
 * @brief Functions for parsing and applying ANSI escape sequences
 */

BorderWide bw;

int click_y;
int click_x;
int exit_code;
unsigned int cmd_key;
bool f_sigwench = false;
uint16_t win_attr;
uint16_t box_attr;
uint m_lines;
uint m_cols;
uint m_begy = -1;
uint m_begx = -1;
uint mouse_support;
int stdin_fd;
int stdout_fd;
uint src_line;
char *src_name;
char fn[MAXLEN];
char em0[MAXLEN];
char em1[MAXLEN];
char em2[MAXLEN];
char em3[MAXLEN];
bool f_ncurses_open = false;
bool f_notcurses_open = false;

UiLogContext ui_log_ctx = {
    .fd = -1,
    .file_spec = "\0",
    .min_level = INFO,
    .localtime = false,
    .timestamp = "\0",
    .color = {
        [FATAL] = "\033[1;31m",   // Bold Red
        [ERROR] = "\033[0;31m",   // Regular Red
        [WARN] = "\033[0;33m",    // Yellow
        [INFO] = "\033[0;32m",    // Green
        [VERBOSE] = "\033[0;36m", // Cyan
        [DEBUG] = "\033[0;34m",   // Blue
        [SILENT] = _("SILENT"),
    },
    .level = {[FATAL] = "FATAL", [ERROR] = "ERROR", [WARN] = "WARN", [INFO] = "INFO", [VERBOSE] = "VERBOSE", [DEBUG] = "DEBUG", [SILENT] = "SILENT"}};

// NOTE: It should be safe to use ui_ctx as a global variable, as it is only
// used for input handling and does not contain any state that would be modified
// by multiple threads. However, if you plan to use this in a multi-threaded
// environment, consider using thread-local storage or mutexes to protect access
// to this structure.

ui_context_t ui_ctx;

int stdin_fd, stdout_fd, stderr_fd, tty_fd, pipe_in, pipe_out;
double GRAY_GAMMA = 1.2; /**< Gamma correction. Set in .minitrc */
double RED_GAMMA = 1.2;
double GREEN_GAMMA = 1.2;
double BLUE_GAMMA = 1.2;

/** BOX WIDE UNICODE CODEPOINTS */
const wchar_t *border_single = L"─│├┤┬┴┼┌┐└┘";
const wchar_t *border_double = L"═║╠╣╦╩╬╔╗╚╝";
const wchar_t *border_rounded = L"─│├┤┬┴┼╭╮╰╯";
const wchar_t *border_heavy = L"━┃┣┫┳┻╋┏┓┗┛";
const wchar_t *border_none = L"           ";

/** MISCELANEOUS UNICODE CODEPOINTS */
const wchar_t *bw_rtl = L"\u256d"; /**< rounded top left */
const wchar_t *bw_rtr = L"\u256e"; /**< rounded top right */
const wchar_t *bw_rbl = L"\u2570"; /**< rounded bottom left */
const wchar_t *bw_rbr = L"\u256f"; /**< rounded bottom right */
const wchar_t *bw_sp = L"\x20";    /**< space */
const wchar_t *bw_ra = L"\u2192";  /**< large right arrow */
const wchar_t *bw_la = L"\u2190";  /**< large left arrow */
const wchar_t *bw_ua = L"\u2191";  /**< large up arrow */
const wchar_t *bw_da = L"\u2193";  /**< large down arrow */
const wchar_t *bw_ran = L"\u276F"; /**< right_angle */
const wchar_t *bw_lan = L"\u276E"; /**< left_angle */
const wchar_t *bw_chk = L"\u2611"; /**< left_angle */
const wchar_t *bw_h09 = L"\u23BD"; /**< horizontal line 9 */

/** colors_text
    @brief Color names for .minitrc overrides
    @details These names are used in .minitrc to specify color overrides The
   order of these names corresponds to the ColorsEnum values */
char const colors_text[][10] = {
    _("black"), _("red"), _("green"), _("yellow"), _("blue"), _("magenta"), _("cyan"),
    _("white"), _("orange"), _("bg"), _("abg"), _("bblack"), _("bred"), _("bgreen"),
    _("byellow"), _("bblue"), _("bcyan"), _("bmagenta"), _("bwhite"), _("borange"), ""};

/*╭──────────────────────────────────────────────────────────────╮
  │ STANDARD UiCells                                             │
  ╰──────────────────────────────────────────────────────────────╯*/
/** UiCells for standard UI elements
    @brief Standard UiCells for various UI elements
    @details These UiCells are used throughout the UI to represent standard
   elements such as default text, fill characters, brackets, normal text,
   highlighted text, box borders, indicators, command lines, titles, line
   numbers, random characters, check marks, and various box characters.
   Each UiCell is initialized with specific attributes and color pairs to ensure
   consistent appearance across the UI. */
UiCell cell_default;
UiCell cell_fill_char;
UiCell cell_brktl;
UiCell cell_brktr;
UiCell cell_nt;
UiCell cell_nt_rev;
UiCell cell_nt_hl;
UiCell cell_nt_hl_rev;
UiCell cell_box;
UiCell cell_ind;
UiCell cell_cmdln;
UiCell cell_title;
UiCell cell_ln;
UiCell cell_ran;
UiCell cell_chk;
UiCell cell_ls;
UiCell cell_rs;
UiCell cell_ts;
UiCell cell_bs;
UiCell cell_tl;
UiCell cell_tr;
UiCell cell_ho;
UiCell cell_ve;
UiCell cell_bl;
UiCell cell_br;
UiCell cell_lt;
UiCell cell_rt;
UiCell cell_tt;
UiCell cell_bt;
UiCell cell_cr;
UiCell cell_sp;
UiCell cell_black_bg;
UiCell cell_red_bg;
UiCell cell_green_bg;
UiCell cell_yellow_bg;
UiCell cell_blue_bg;
UiCell cell_cyan_bg;
UiCell cell_magenta_bg;
UiCell cell_white_bg;

/*╭──────────────────────────────────────────────────────────────╮
  │ STANDARD Color Pairs                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/** Color pairs for standard UI elements
    @brief Standard color pairs for various UI elements
    @details These color pairs are used throughout the UI to represent standard
   elements such as default text, fill characters, brackets, normal text,
   highlighted text, box borders, indicators, command lines, titles, line
   numbers, and various colors. Each color pair is initialized with specific
   foreground and background colors to ensure consistent appearance across the
   UI. */
ushort cp_box;       /**< border */
ushort cp_ind;       /**< indicator character */
ushort cp_cmdln;     /**< command line */
ushort cp_title;     /**< border title */
ushort cp_nt;        /**< normal text */
ushort cp_nt_rev;    /**< normal text reverse */
ushort cp_nt_hl;     /**< normal text highlight */
ushort cp_nt_hl_rev; /**< normal text highlight reverse */
ushort cp_ln;        /**< line numbers */
ushort cp_default;   /**< default color pair */
ushort cp_fill_char; /**< field fill characters */
ushort cp_brackets;  /**< field enclosure brackets */
ushort cp_black;     /**< black */
ushort cp_red;       /**< red */
ushort cp_green;     /**< green */
ushort cp_yellow;    /**< yellow */
ushort cp_blue;      /**< blue */
ushort cp_cyan;      /**< cyan */
ushort cp_magenta;   /**< magenta */
ushort cp_white;     /**< white */

/*╭──────────────────────────────────────────────────────────────╮
  │ STANDARD VGA Colors                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
/** STDRGB
    @brief Standard RGB values for VGA colors
    @details This array contains the standard RGB values for the 16 VGA colors.
   Each entry corresponds to a color in the VGA palette, with the first entry
   representing black and the last entry representing white. These values are
   used for color initialization and rendering in the UI. */
STDRGB std_color[] = {
    {0, 0, 0},
    {128, 0, 0},
    {0, 128, 0},
    {128, 128, 0},
    {0, 0, 128},
    {128, 0, 128},
    {0, 128, 128},
    {192, 192, 192},
    {128, 128, 128},
    {255, 0, 0},
    {0, 255, 0},
    {255, 255, 0},
    {0, 0, 255},
    {255, 0, 255},
    {0, 255, 255},
    {255, 255, 255}};

bool ui_init_clr_palette(SIO *sio);
/*╭──────────────────────────────────────────────────────────────╮
  │ INITIALIZATION                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_initialize_sio
    @brief Initialize the SIO structure and set up color pairs and UiCells
    @ingroup window_support
    @param sio Pointer to the SIO structure containing color settings
    @details This function initializes the SIO structure, sets up gamma correction values,
   initializes the color palette, and creates standardized color pairs and UiCells
   for various UI elements. It ensures that the UI is ready for rendering with the
   specified color settings. */
void ui_initialize_sio(SIO *sio) {
    /** gamma correction values */
    /** These are read from ~/.minitrc */
    /** used when initializing colors */
    ui->sio = sio;
    RED_GAMMA = sio->red_gamma;
    GREEN_GAMMA = sio->green_gamma;
    BLUE_GAMMA = sio->blue_gamma;
    GRAY_GAMMA = sio->gray_gamma;
    ui_init_clr_palette(sio);
    /*╭──────────────────────────────────────────────────────────────╮
      │ INITIALIZE STANDARDIZED COLOR PAIRS                          │
      ╰──────────────────────────────────────────────────────────────╯*/
    cp_default = ui_add_pair(CLR_NT_FG, CLR_NT_BG);
    cp_fill_char = ui_add_pair(CLR_FILL_CHAR_FG, CLR_FILL_CHAR_BG);
    cp_brackets = ui_add_pair(CLR_BRACKETS_FG, CLR_BRACKETS_BG);
    cp_nt = ui_add_pair(CLR_NT_FG, CLR_NT_BG);
    cp_nt_rev = ui_add_pair(CLR_NT_REV_FG, CLR_NT_REV_BG);
    cp_nt_hl_rev = ui_add_pair(CLR_NT_HL_REV_FG, CLR_NT_HL_REV_BG);
    cp_nt_hl = ui_add_pair(CLR_NT_HL_FG, CLR_NT_HL_BG);
    cp_box = ui_add_pair(CLR_BOX_FG, CLR_BOX_BG);
    cp_ind = ui_add_pair(CLR_IND_FG, CLR_IND_BG);
    cp_title = ui_add_pair(CLR_TITLE_FG, CLR_TITLE_BG);
    cp_ln = ui_add_pair(CLR_LN_FG, CLR_LN_BG);
    cp_cmdln = ui_add_pair(CLR_CMDLN_FG, CLR_CMDLN_BG);

    cp_black = ui_add_pair(CLR_FG, CLR_BLACK);
    cp_red = ui_add_pair(CLR_FG, CLR_RED);
    cp_green = ui_add_pair(CLR_FG, CLR_GREEN);
    cp_yellow = ui_add_pair(CLR_BG, CLR_YELLOW);
    cp_blue = ui_add_pair(CLR_FG, CLR_BLUE);
    cp_cyan = ui_add_pair(CLR_FG, CLR_CYAN);
    cp_magenta = ui_add_pair(CLR_FG, CLR_MAGENTA);
    cp_white = ui_add_pair(CLR_FG, CLR_WHITE);
    /*╭──────────────────────────────────────────────────────────────╮
      │ INITIALIZE STANDARDIZED UiCells                              │
      ╰──────────────────────────────────────────────────────────────╯*/
    cell_default = ui_cell_from_ucp(bw_sp, &sio->nt_fg, &sio->nt_bg);
    cell_fill_char = ui_cell_from_ucp(bw_sp, &sio->fill_char_fg, &sio->fill_char_bg);
    mbstate_t mbstate;
    memset(&mbstate, 0, sizeof(mbstate));
    wchar_t brktl = sio->brackets[0];
    cell_brktl = ui_cell_from_ucp(&brktl, &sio->brackets_fg, &sio->brackets_bg);
    wchar_t brktr = sio->brackets[1];
    cell_brktr = ui_cell_from_ucp(&brktr, &sio->brackets_fg, &sio->brackets_bg);
    cell_nt = ui_cell_from_ucp(bw_sp, &sio->nt_fg, &sio->nt_bg);
    cell_nt_rev = ui_cell_from_ucp(bw_sp, &sio->nt_rev_fg, &sio->nt_rev_bg);
    cell_nt_hl = ui_cell_from_ucp(bw_sp, &sio->nt_hl_fg, &sio->nt_hl_bg);
    cell_nt_hl_rev = ui_cell_from_ucp(bw_sp, &sio->nt_hl_rev_fg, &sio->nt_hl_rev_bg);
    cell_box = ui_cell_from_ucp(bw_sp, &sio->box_fg, &sio->box_bg);
    cell_cmdln = ui_cell_from_ucp(bw_sp, &sio->cmdln_fg, &sio->cmdln_bg);
    cell_title = ui_cell_from_ucp(bw_sp, &sio->title_fg, &sio->title_bg);
    cell_sp = ui_cell_from_ucp(bw_sp, &sio->nt_fg, &sio->nt_bg);
    cell_ln = ui_cell_from_ucp(bw_sp, &sio->ln_fg, &sio->ln_bg);
    cell_ind = ui_cell_from_ucp(bw_sp, &sio->ind_fg, &sio->ind_bg);
    cell_ran = ui_cell_from_ucp(bw_ran, &sio->ran_fg, &sio->ran_bg);
    cell_chk = ui_cell_from_ucp(bw_chk, &sio->box_fg, &sio->box_bg);
    cell_tl = ui_cell_from_ucp(&bw_tl, &sio->box_fg, &sio->box_bg);
    cell_tr = ui_cell_from_ucp(&bw_tr, &sio->box_fg, &sio->box_bg);
    cell_bl = ui_cell_from_ucp(&bw_bl, &sio->box_fg, &sio->box_bg);
    cell_br = ui_cell_from_ucp(&bw_br, &sio->box_fg, &sio->box_bg);
    cell_ho = ui_cell_from_ucp(&bw_ho, &sio->box_fg, &sio->box_bg);
    cell_ve = ui_cell_from_ucp(&bw_ve, &sio->box_fg, &sio->box_bg);
    cell_lt = ui_cell_from_ucp(&bw_lt, &sio->box_fg, &sio->box_bg);
    cell_rt = ui_cell_from_ucp(&bw_rt, &sio->box_fg, &sio->box_bg);
    cell_tt = ui_cell_from_ucp(&bw_tt, &sio->box_fg, &sio->box_bg);
    cell_bt = ui_cell_from_ucp(&bw_bt, &sio->box_fg, &sio->box_bg);
    cell_cr = ui_cell_from_ucp(&bw_cr, &sio->box_fg, &sio->box_bg);
    cell_black_bg = ui_cell_from_ucp(bw_sp, &sio->white, &sio->black);
    cell_red_bg = ui_cell_from_ucp(bw_sp, &sio->white, &sio->red);
    cell_green_bg = ui_cell_from_ucp(bw_sp, &sio->black, &sio->green);
    cell_yellow_bg = ui_cell_from_ucp(bw_sp, &sio->black, &sio->yellow);
    cell_blue_bg = ui_cell_from_ucp(bw_sp, &sio->white, &sio->blue);
    cell_cyan_bg = ui_cell_from_ucp(bw_sp, &sio->black, &sio->cyan);
    cell_magenta_bg = ui_cell_from_ucp(bw_sp, &sio->black, &sio->magenta);
    cell_white_bg = ui_cell_from_ucp(bw_sp, &sio->black, &sio->white);
}

/*╭──────────────────────────────────────────────────────────────╮
  │ INITIALIZE THE UI COLOR PALETTE                              │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_init_clr_palette
    @brief Initialize the color palette for the UI
    @ingroup window_support
    @param sio Pointer to the SIO structure containing color settings
    @return true on success, false on failure
    @details This function initializes the color palette for the UI by setting up
   standard colors and their corresponding RGB values. It uses the ui_chg_color
   function to set each color in the SIO structure. The function returns true if
   all colors are successfully initialized, and false if any errors occur during
   the process. */
bool ui_init_clr_palette(SIO *sio) {
    ui_chg_color(CLR_BLACK, &sio->black);
    ui_chg_color(CLR_RED, &sio->red);
    ui_chg_color(CLR_GREEN, &sio->green);
    ui_chg_color(CLR_YELLOW, &sio->yellow);
    ui_chg_color(CLR_BLUE, &sio->blue);
    ui_chg_color(CLR_MAGENTA, &sio->magenta);
    ui_chg_color(CLR_CYAN, &sio->cyan);
    ui_chg_color(CLR_WHITE, &sio->white);
    ui_chg_color(CLR_BBLACK, &sio->bblack);
    ui_chg_color(CLR_BRED, &sio->bred);
    ui_chg_color(CLR_BGREEN, &sio->bgreen);
    ui_chg_color(CLR_BYELLOW, &sio->byellow);
    ui_chg_color(CLR_BBLUE, &sio->bblue);
    ui_chg_color(CLR_BMAGENTA, &sio->bmagenta);
    ui_chg_color(CLR_BCYAN, &sio->bcyan);
    ui_chg_color(CLR_BWHITE, &sio->bwhite);
    ui_chg_color(CLR_BORANGE, &sio->borange);
    ui_chg_color(CLR_FG, &sio->fg);
    ui_chg_color(CLR_BG, &sio->bg);
    ui_chg_color(CLR_BOX_FG, &sio->box_fg);
    ui_chg_color(CLR_BOX_BG, &sio->box_bg);
    ui_chg_color(CLR_IND_FG, &sio->ind_fg);
    ui_chg_color(CLR_IND_BG, &sio->ind_bg);
    ui_chg_color(CLR_TITLE_BG, &sio->title_bg);
    ui_chg_color(CLR_LN_FG, &sio->ln_fg);
    ui_chg_color(CLR_LN_BG, &sio->ln_bg);
    ui_chg_color(CLR_NT_FG, &sio->nt_fg);
    ui_chg_color(CLR_NT_BG, &sio->nt_bg);
    ui_chg_color(CLR_NT_REV_FG, &sio->nt_rev_fg);
    ui_chg_color(CLR_NT_REV_BG, &sio->nt_rev_bg);
    ui_chg_color(CLR_NT_HL_FG, &sio->nt_hl_fg);
    ui_chg_color(CLR_NT_HL_BG, &sio->nt_hl_bg);
    ui_chg_color(CLR_NT_HL_REV_FG, &sio->nt_hl_rev_fg);
    ui_chg_color(CLR_NT_HL_REV_BG, &sio->nt_hl_rev_bg);
    ui_chg_color(CLR_FILL_CHAR_FG, &sio->fill_char_fg);
    ui_chg_color(CLR_FILL_CHAR_BG, &sio->fill_char_bg);
    ui_chg_color(CLR_BRACKETS_FG, &sio->brackets_fg);
    ui_chg_color(CLR_BRACKETS_BG, &sio->brackets_bg);
    ui_color_cnt = CLR_NCOLORS;
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ MBC_TO_WC                                                    │
  ╰──────────────────────────────────────────────────────────────╯*/
/** mbc_to_wc
    @brief Convert a multibyte character to a wide character
    @ingroup window_support
    @param wc Output array for wide characters (size 2)
    @param mbc Input multibyte character
    @details This function converts a single multibyte character to a wide
   character. It uses the mbrtowc function to perform the conversion and handles
   any errors by setting the output to a question mark ('?') if the conversion
   fails. The output array is null-terminated. */
void ui_mbc_to_wc(wchar_t wc[2], const char mbc) {
    wc[0] = wc[1] = L'\0';
    mbstate_t state = {};
    size_t len = mbrtowc(wc, &mbc, MB_CUR_MAX, &state);
    if (len <= 0) {
        wc[0] = L'?';
        wc[1] = L'\0';
        len = 1;
    }
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_MBSTR_TO_WCSTR                                            │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_mbstr_to_wcstr
    @brief Convert a multibyte string to a wide character string
    @ingroup conversion
    @param mb_str Input multibyte string
    @return Pointer to the newly allocated wide character string, or nullptr on error
    @details This function converts a null-terminated multibyte string to a wide
   character string. It first calculates the required length for the wide
   character string, allocates memory for it, and then performs the conversion.
   The caller is responsible for freeing the allocated memory. If an error occurs
   during conversion, the function returns nullptr. */
wchar_t *ui_mbstr_to_wcstr(const char *mb_str) {
    const char *src_ptr = mb_str;
    mbstate_t state = {};
    size_t wc_count = mbsrtowcs(NULL, &src_ptr, 0, &state);
    if (wc_count == (size_t)-1)
        return nullptr;
    src_ptr = mb_str;
    wmemset((wchar_t *)&state, 0, sizeof(state) / sizeof(wchar_t));
    wchar_t *wc_str = malloc((wc_count + 1) * sizeof(wchar_t));
    if (!wc_str)
        return nullptr;
    mbsrtowcs(wc_str, &src_ptr, wc_count + 1, &state);
    return wc_str;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ABEND                                                     │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_abend
    @brief Handle abnormal termination of the program
    @ingroup window_support
    @param ec exit code to return to the operating system
    @param s message describing the reason for termination
    @details This function is called when the program encounters a critical error
   that requires it to terminate. It performs necessary cleanup, restores terminal
   settings, and outputs an error message to stderr before exiting with the
   specified exit code. */
void ui_abend(int ec, char *s) {
    ui_shutdown();
    restore_shell_tioctl();
    sig_dfl_mode();
    fprintf(stderr, _("\n\nABEND: %s (code: %d)\n"), s, ec);
    exit(EXIT_FAILURE);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_TRACKED_SFC_BOX                                           │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_tracked_sfc_box_com
    @brief Create a new surface with a box window
    @ingroup window_support
    @param wlines Number of lines for the window
    @param wcols Number of columns for the window
    @param wbegy Starting Y position for the window
    @param wbegx Starting X position for the window
    @param wtitle Title for the window
    @return 0 on success, -1 on error
    @details This function creates a new surface and adds a box window to it.
   It checks if the maximum number of surfaces has been exceeded and adjusts the
   window size based on the screen size. The new surface is stored in the global
   ui_surface array, and the surface pointer (sfc_ptr) is incremented. The window
   is then rendered on the screen.
 */
int ui_tracked_sfc_box(uint wlines, uint wcols, uint wbegy, uint wbegx, const char *wtitle) {
    if (sfc_ptr >= SFC_MAX) {
        ui_log(ERROR, _("Maximum number of surfaces (%d) exceeded"), SFC_MAX);
        exit(EXIT_FAILURE);
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    wlines = min(wlines, maxy);
    wcols = min(wcols, maxx);
    sfc_ptr++;
    ui_surface[sfc_ptr] = ui_surface_box(nullptr, 0, wlines + 2, wcols + 2, wbegy, wbegx, wtitle);
    UiSurface *sfc = ui_surface[sfc_ptr];
    ui_surface_addwin(sfc, WIN, BOX, wlines, wcols, 1, 1);
    ui_render();
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_TRACKED_SFC_SPLIT_BOX                                     │
  ╰──────────────────────────────────────────────────────────────╯*/
/** surface_split_box_win_new
    @brief Create a new surface with a split box window
    @ingroup window_support
    @param wlines Number of lines for the main window
    @param wcols Number of columns for the main window
    @param split_y Y position for the split line
    @param split_x X position for the split line (not implemented yet)
    @param wbegy Starting Y position for the window
    @param wbegx Starting X position for the window
    @param wtitle Title for the window
    @return 0 on success, -1 on error
    @details This function creates a new surface and adds a split box window to it.
   It checks if the maximum number of surfaces has been exceeded and adjusts the
   window size based on the screen size. The new surface is stored in the global
   ui_surface array, and the surface pointer (sfc_ptr) is incremented. The main
   window and the split window are then rendered on the screen, with a separator
   line displayed at the specified Y position.
 */
int ui_tracked_sfc_split_box(uint wlines, uint wcols, uint split_y, uint split_x, uint wbegy, uint wbegx, const char *wtitle) {
    if (sfc_ptr >= SFC_MAX) {
        ui_log(ERROR, _("Maximum number of surfaces (%d) exceeded"), SFC_MAX);
        exit(EXIT_FAILURE);
    }
    if (wlines == 0 || wcols == 0) {
        ui_log(ERROR, _("Invalid window size: lines=%d, cols=%d"), wlines, wcols);
        return -1;
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    if (wbegy > maxy || wbegx > maxx) {
        ui_log(ERROR, _("Invalid window position: wbegy=%d, wbegx=%d, wlines=%d, wcols=%d"), wbegy, wbegx, wlines, wcols);
        return -1;
    }
    wlines = min(wlines, maxy);
    wcols = min(wcols, maxx);
    split_x = min(split_x, maxx); // not implemented yet
    uint split_wlines = min(wlines + split_y + 1, maxy);
    wcols = min(wcols, maxx);
    sfc_ptr++;
    ui_surface[sfc_ptr] = ui_surface_box(nullptr, 0, split_wlines + 2, wcols + 2, wbegy, wbegx, wtitle);
    UiSurface *sfc = ui_surface[sfc_ptr];

    ui_surface_addwin(sfc, WIN, BOX, wlines, wcols, 1, 1);
    ui_bkgd(sfc, WIN, &cell_nt);
    ui_werase(sfc, WIN);
    ui_border_ysplit(sfc, BOX, wlines + 1);
    ui_surface_addwin(sfc, WIN2, BOX, 2, wcols, wlines + 2, 1);
    ui_bkgd(sfc, WIN2, &cell_nt);
    ui_werase(sfc, WIN2);
    ui_curs_set(0);
#ifdef DEBUG_IMMED_UI
    ui_render();
#endif
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_CM_SURFACE_DESTROY                                        │ ╰──────────────────────────────────────────────────────────────╯*/
/** ui_cm_destroy_surface
    @brief Destroy the most recently created surface
    @ingroup window_support
    @return 0 on success, -1 if no surfaces exist
    @details This function destroys the most recently created surface and decrements the surface pointer. It should be called when a surface is no longer needed to free up resources. If there are no surfaces to destroy, it returns -1.
    @note The difference between this function and ui_surface_destroy() is that this function destroys the surface pointed to by the surface pointer (sfc_ptr) and decrements the surface pointer after destroying the surface.
 */
int ui_cm_surface_destroy(UiSurface *sfc) {
    ui_surface_destroy(sfc);
    sfc_ptr--;
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_BORDER_DRAW                                               │ ╰──────────────────────────────────────────────────────────────╯*/
/** ui_border_display
    @brief Display a box around the specified window
    @ingroup window_support
    @param sfc Pointer to the surface containing the window
    @param w Window identifier for the window to display the box around
    @details This function displays a border around the specified window using the standard box characters. It calculates the maximum dimensions of the window and displays the top, bottom, left, and right borders accordingly. Use this function when you want to visually separate a window from its surroundings.
 */

int ui_border_display(UiSurface *sfc, ss_t w) {
    uint maxy = ui_getmaxy(sfc, w);
    uint maxx = ui_getmaxx(sfc, w);
    uint y = 0;
    uint x = 0;
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_tl, 1);
    for (x = 1; x < maxx - 1; x++)
        ui_mvwadd_wchnstr(sfc, w, y, x, &cell_ho, 1);
    ui_mvwadd_wchnstr(sfc, w, y, maxx - 1, &cell_tr, 1);
    for (y = 1; y < maxy - 1; y++) {
        ui_mvwadd_wchnstr(sfc, w, y, 0, &cell_ve, 1);
        ui_mvwadd_wchnstr(sfc, w, y, maxx - 1, &cell_ve, 1);
    }
    ui_mvwadd_wchnstr(sfc, w, y, 0, &cell_bl, 1);
    for (x = 1; x < maxx - 1; x++)
        ui_mvwadd_wchnstr(sfc, w, y, x, &cell_ho, 1);
    ui_mvwadd_wchnstr(sfc, w, y, maxx - 1, &cell_br, 1);
#ifdef DEBUG_IMMED_UI
    ui_render();
#endif
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_BORDER_YSPLIT                                             │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_border_ysplit
    @brief Display a box with a separator line around the specified window
    @ingroup window_support
    @param sfc Pointer to the surface containing the window
    @param w Pointer to the window to display the box around
    @param y Line number where the separator line should be displayed
    @details This function displays a box around the specified window, similar to
   border_display(), but it also includes a horizontal separator line that divides the box
   into two sections. The separator line is displayed at a fixed position (line 00,
   page 00) and extends across the width of the box. Use this function when you
   want to visually separate two sections within a window, such as for a header
   and content area. */
int ui_border_ysplit(UiSurface *sfc, ss_t w, uint y) {
    uint maxx = ui_getmaxx(sfc, w);
    ui_mvwadd_wchnstr(sfc, w, y, 0, &cell_lt, 1);
    for (uint x = 1; x < maxx - 1; x++)
        ui_mvwadd_wchnstr(sfc, w, y, x, &cell_ho, 1);
    ui_mvwadd_wchnstr(sfc, w, y, maxx - 1, &cell_rt, 1);
#ifdef DEBUG_IMMED_UI
    ui_render();
#endif
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_BORDER_YSPLIT_TEXT                                        │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_border_ysplit_text
    @brief Display a box with a separator line and text around the specified window
    @ingroup window_support
    @param sfc Pointer to the surface to display the box around
    @param text_in Text to display in the middle of the separator line
    @param separator_line Line number where the separator line should be displayed
    @details This function displays a box around the specified window, similar to
   border_display(), but it also includes a horizontal separator line that divides the box
   into two sections. The separator line is displayed at the specified line number and
   extends across the width of the box, with the provided text displayed in the
   middle of the line. Use this function when you want to visually separate two
   sections within a window and label the separator with descriptive text. */
int ui_border_ysplit_text(UiSurface *sfc, char *text_in, uint separator_line) {
    char text[MAXLEN];
    uint maxx = ui_getmaxx(sfc, BOX);
    uint l;
    uint y = separator_line;
    uint x = 0;
    // Display the horizontal line with text in the middle, so we start by
    // displaying the left edge, then the text, then the right edge, and finally
    // fill in the horizontal line on either side of the text.
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_lt, 1);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_ho, 1);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_rt, 1);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_sp, 1);
    strnz__cpy(text, text_in, maxx - 7);
    wchar_t *text_wc;
    text_wc = ui_mbstr_to_wcstr(text);
    l = wcswidth(text_wc, wcslen(text_wc));
    ui_bkgdset(sfc, BOX, &cell_nt_hl);
    ui_mvwaddnwstr(sfc, BOX, y, x, text_wc, l);
    x += l;
    l = min(l, maxx - 7);
    free(text_wc);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_sp, 1);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_lt, 1);
    while (x < maxx - 1)
        ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_ho, 1);
    ui_mvwadd_wchnstr(sfc, BOX, y, x++, &cell_rt, 1);
#ifdef DEBUG_IMMED_UI
    ui_render();
#endif
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_BORDER_TITLE                                              │
  ╰──────────────────────────────────────────────────────────────╯*/
/** ui_border_title
    @brief Display a box with a title around the specified window
    @ingroup window_support
    @param box Pointer to the window to display the box around
    @param title Title text to display at the top of the box
    @details This function displays a box around the specified window, similar to
   border_display(), but it also includes a title at the top of the box. The title
   is displayed in the center of the top edge of the box, and the horizontal line
   is displayed on either side of the title. Use this function when you want to
   visually label a window with a title. */
int ui_border_title(UiSurface *sfc, ss_t w, const char *title) {
    if (!title || !*title)
        return 0;
    uint y = 0;
    uint x = 0;
    uint l;
    uint maxx = ui_getmaxx(sfc, w);
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_tl, 1);
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_rt, 1);
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_sp, 1);
    wchar_t *title_wc;
    title_wc = ui_mbstr_to_wcstr(title);
    l = wcswidth(title_wc, wcslen(title_wc));
    l = min(l, maxx - 7);
    ui_bkgdset(sfc, w, &cell_title);
    ui_mvwaddnwstr(sfc, w, y, x, title_wc, l);
    ui_bkgdset(sfc, w, &cell_box);
    x += l;
    free(title_wc);
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_sp, 1);
    ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_lt, 1);
    while (x < maxx - 1) {
        ui_mvwadd_wchnstr(sfc, w, y, x++, &cell_ho, 1);
    }
#ifdef DEBUG_IMMED_UI
    ui_render();
#endif
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_NEW_CHYRON                                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/** new_chyron
    @brief Create new chyron structure
    @ingroup UiChyron
    @return pointer to new chyron structure
    @details This function allocates memory for a new chyron structure and its
   associated keys. It initializes the structure to zero and returns a pointer
   to the newly created chyron. If memory allocation fails, it calls ui_abend() to
   terminate the program with an error message.
 */
UiChyron *ui_new_chyron(UiSurface *sfc, ss_t w) {
    UiChyron *chyron = (UiChyron *)calloc(1, sizeof(UiChyron));
    if (!chyron) {
        ui_abend(-1, _("calloc chyron failed"));
        return nullptr;
    }
    chyron->sfc = sfc;
    chyron->w = w;
    for (int i = 0; i < CHYRON_KEYS; i++) {
        chyron->key[i] = (UiChyronKey *)calloc(1, sizeof(UiChyronKey));
        if (!chyron->key[i]) {
            ui_abend(-1, _("calloc chyron->key[i] failed"));
            return nullptr;
        }
    }
    return chyron;
}

/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ASSIGN_CHYRON_WIN                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Assign surface and window to chyron structure
    @ingroup UiChyron
    @param chyron pointer to UiChyron structure
    @param sfc pointer to UiSurface structure
    @param win window index (WIN or BOX)
    @param w window identifier for the chyron
    @param y line number for chyron display
    @return 0 on success, -1 on error
    @details This function assigns the specified surface and window to the chyron
   structure. It also sets the line number for displaying the chyron. If the
   input string y is "-", it sets the line number to the last line of the
   surface. Otherwise, it converts the string y to an integer and sets it as the
   line number, ensuring it does not exceed the maximum line number of the
   surface.
    @note Drop-down menus from the chyron will be added in the future
 */
int ui_assign_chyron_win(UiChyron *chyron, UiSurface *sfc, ss_t w, char *y) {
    bool a_toi_error = false;
    if (!sfc)
        return -1;
    chyron->sfc = sfc;
    chyron->w = w;
    if (*y == '-')
        chyron->y = ui_getmaxy(sfc, w) - 1;
    else {
        chyron->y = a_toi(y, &a_toi_error);
        if (a_toi_error)
            return -1;
        chyron->y = min(chyron->y, ui_getmaxy(sfc, w) - 1);
    }
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_DESTROY_CHYRON                                            │ ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Destroy UiChyron structure
    @ingroup UiChyron
    @param chyron pointer to UiChyron structure
    @return nullptr
 */
UiChyron *ui_destroy_chyron(UiChyron *chyron) {
    uint i;

    if (!chyron)
        return nullptr;
    for (i = 0; i < CHYRON_KEYS; i++) {
        if (chyron->key[i]) {
            free(chyron->key[i]);
            chyron->key[i] = nullptr;
        }
    }
    free(chyron);
    chyron = nullptr;
    return chyron;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ IS_SET_CHYRON_KEY                                            │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Check if function key label is set
    @ingroup UiChyron
    @param chyron structure
    @param k Function key index (0-19)
    @return true if set, false if not set */
bool ui_is_set_chyron_key(UiChyron *chyron, uint k) {
    if (chyron->key[k]->text[0] != '\0')
        return true;
    else
        return false;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_SET_CHYRON_KEY_CB                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Set chyron key with color pair (cp)
    @ingroup UiChyron
    @param chyron structure
    @param k chyron key index (0-19)
    @param s chyron key label
    @param kc chyron key code
    @param cell_base color pair for chyron key label
    @details This function is like set_chyron_key, except it includes a color
   pair numbers */
void ui_set_chyron_key_cb(UiChyron *chyron, uint k, char *s, uint kc, UiCell cell_base) {
    if (*s != '\0')
        ssnprintf(chyron->key[k]->text, CHYRON_KEY_MAXLEN - 1, "%s", s);
    else
        chyron->key[k]->text[0] = '\0';
    chyron->key[k]->keycode = kc;
    chyron->key[k]->active = true;
    chyron->key[k]->cell_base = cell_base;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_SET_CHYRON_KEY                                            │
  ╰──────────────────────────────────────────────────────────────╯*/
/** set_chyron_key
    @brief Set chyron key with default color pair (cp_nt_rev)
    @ingroup UiChyron
    @param chyron structure
    @param k chyron key index (0-19)
    @param s chyron key label
    @param kc chyron key code
    @details This function sets the label and keycode for a function key in the
   chyron structure. It uses the default color pair cp_nt_rev for the key
   label. If the input string s is not empty, it copies the string into the
   chyron key's text field. If the input string is empty, it sets the first
   character of the text field to '\0' to indicate that the key is not set.
   The keycode is stored in the chyron key's keycode field, and the color pair
   index is set to cp_nt_rev.
 */
void ui_set_chyron_key(UiChyron *chyron, uint k, char *s, uint kc) {
    if (*s != '\0')
        ssnprintf(chyron->key[k]->text, CHYRON_KEY_MAXLEN - 1, "%s", s);
    else
        chyron->key[k]->text[0] = '\0';
    chyron->key[k]->keycode = kc;
    chyron->key[k]->active = true;
    chyron->key[k]->cell_base = cell_nt_rev;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_UNSET_CHYRON_KEY                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Unset chyron key
    @ingroup UiChyron
    @param chyron structure
    @param k chyron_key index
*/
void ui_unset_chyron_key(UiChyron *chyron, uint k) {
    chyron->key[k]->text[0] = '\0';
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ACTIVATE_CHYRON_KEY                                       │
  ╰──────────────────────────────────────────────────────────────╯*/

/** activate chyron key
    @ingroup UiChyron
    @param chyron structure
    @param k chyron_key index
*/
void ui_activate_chyron_key(UiChyron *chyron, uint k) {
    chyron->key[k]->active = true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ACTIVATE_ALL_CHYRON_KEYS                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Deactivate chyron key
    @ingroup UiChyron
    @param chyron structure
*/
void ui_activate_all_chyron_keys(UiChyron *chyron) {
    for (int k = 0; k < CHYRON_KEYS; k++)
        chyron->key[k]->active = true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_DEACTIVATE_CHYRON_KEY                                     │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Deactivate chyron key
    @ingroup UiChyron
    @param chyron structure
    @param k chyron_key index
*/
void ui_deactivate_chyron_key(UiChyron *chyron, uint k) {
    chyron->key[k]->active = false;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_DEACTIVATE_ALL_CHYRON_KEYS                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Deactivate all chyron keys
    @ingroup UiChyron
    @param chyron structure
*/
void ui_deactivate_all_chyron_keys(UiChyron *chyron) {
    for (int k = 0; k < CHYRON_KEYS; k++)
        chyron->key[k]->active = false;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ COMPILE_CHYRON                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
   @brief construct the chyron string from the chyron structure
    @ingroup UiChyron
    @param chyron
    @details The chyron string is constructed by concatenating the labels of the
   set keys, separated by _(" | "). The end_pos values for each key are set to
   determine the zones for mouse clicks. When a mouse click occurs, the
   get_chyron_key function uses the end_pos values to determine which key was
   clicked based on the X position of the click.
*/
void ui_compile_chyron(UiChyron *chyron) {
    uint end_pos = 0;
    uint k = 0;
    uint pos = 0;
    UiCell cell_base = cell_nt_rev;
    UiCell *cx;
    char tmp_str[MAXLEN];
    while (k < CHYRON_KEYS) {
        if (chyron->key[k]->text[0] == '\0' || !chyron->key[k]->active) {
            k++;
            continue;
        }
        cell_base = chyron->key[k]->cell_base;
        if (end_pos == 0) {
            cx = chyron->cmplx_buf;
            ui_mbstr_to_cellstr(chyron->sfc, chyron->w,
                                cx,
                                " ",
                                &cell_base,
                                &pos,
                                MAXLEN - 1);
        } else {
            ui_mbstr_to_cellstr(chyron->sfc, chyron->w,
                                chyron->cmplx_buf,
                                "|",
                                &cell_base,
                                &pos,
                                MAXLEN - 1);
        }
        cx = chyron->cmplx_buf;
        ui_mbstr_to_cellstr(chyron->sfc, chyron->w, cx, chyron->key[k]->text, &cell_base, &pos, MAXLEN - 1);
        end_pos = pos;
        chyron->l = end_pos;
        chyron->key[k]->end_pos = end_pos;
        ssnprintf(tmp_str, MAXLEN - 1, _("k=%d, text=%s, end_pos=%d"), k,
                  chyron->key[k]->text, chyron->key[k]->end_pos);
        k++;
    }
    ui_mbstr_to_cellstr(chyron->sfc, chyron->w, chyron->cmplx_buf, " ", &cell_base, &pos, MAXLEN - 1);
    chyron->l = end_pos;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ DISPLAY_CHYRON                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
 *   @brief Display chyron on the specified line and column of the surface
    @ingroup UiChyron
    @param sfc Pointer to the UiSurface structure
    @param w Window index (WIN or BOX)
    @param chyron Pointer to the UiChyron structure
    @param line Line number where the chyron should be displayed
    @param col Column number where the chyron should start
    @details This function displays the compiled chyron string on the specified
   line and column of the given surface. It first moves the cursor to the
   specified position, clears to the end of the line, and then writes the chyron
   string. Finally, it moves the cursor back to the specified column for user
   input.
 */
void ui_display_chyron(UiSurface *sfc, ss_t w, UiChyron *chyron, uint line, uint col) {
    chyron->y = line;
    ui_wmove(sfc, w, line, 0);
    ui_wclrtoeol(sfc, w);
    ui_wmove(sfc, w, line, 0);
    ui_mvwadd_wchstr(sfc, w, line, 0, chyron->cmplx_buf);
    ui_wmove(sfc, w, line, col);
    return;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ GET_CHYRON_KEY                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Get keycode from chyron
    @ingroup UiChyron
    @param chyron structure
    @param x Mouse X position
    @return Keycode
    @details This function uses the end_pos values set in compile_chyron
    to determine which key was clicked.
    The chyron functions provide xwgetch() with a mechanism to translate
    mouse click positions into key codes based on the labels set in the chyron
   structure. When a mouse click occurs, xwgetch() can call get_chyron_key()
   with the X position of the click to determine which function key was clicked,
   allowing for dynamic and customizable function key behavior in the chyron
   area of the interface.
*/
int ui_get_chyron_key(UiChyron *chyron, uint x) {
    uint i = 0;
    uint k = -1;
    while (i < CHYRON_KEYS - 1) {
        if (chyron->key[i]->text[0] != '\0' && chyron->key[i]->active)
            if (chyron->key[i]->end_pos >= x) {
                k = i;
                break;
            }
        i++;
    }
    return chyron->key[k]->keycode;
}
/** @brief Convert RGB color to XTerm 256 color index
    @ingroup color_management
    @param rgb RGB color
    @return XTerm 256 color index
    @details This function converts an RGB color to the nearest XTerm 256 color
   index. It first checks if the color is a shade of gray, and if so, it uses
   the gray ramp. Otherwise, it calculates the nearest color in the 6x6x6 color
   cube.
 */
static inline uint cube_idx(uint c) {
    if (c < 48)
        return 0;
    if (c < 115)
        return 1;
    return (c - 35) / 40; // maps 115..154->2, 155..194->3, 195..234->4, 235..255->5
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_RGB_TO_XTERM256_IDX                                       │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Convert RGB color to XTerm 256 color index
    @ingroup color_management
    @param rgb RGB color
    @return XTerm 256 color index
    @details This function converts an RGB color to the nearest XTerm 256 color
   index. It first checks if the color is a shade of gray, and if so, it uses
   the gray ramp. Otherwise, it calculates the nearest color in the 6x6x6 color
   cube. */
uint ui_rgb_to_xterm256_idx(RGB *rgb) {
    if (rgb->r == rgb->g && rgb->g == rgb->b) {
        if (rgb->r < 8)
            return 16;
        if (rgb->r > 243)
            return 231;
        return ((rgb->r - 3) / 10) + 232; // maps 8..12->232, ..., 238..242->255
    }
    uint r_index = cube_idx(rgb->r);
    uint g_index = cube_idx(rgb->g);
    uint b_index = cube_idx(rgb->b);
    return 16 + (36 * r_index) + (6 * g_index) + b_index;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_XTERM256_IDX_TO_RGB                                       │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Convert XTerm 256 color index to RGB
    @ingroup color_management
    @param idx XTerm 256 color index
    @return RGB color
    @details This function converts an XTerm 256 color index to an RGB color. It
   first checks if the index is in the standard 16 colors, then checks if it's
   in the 6x6x6 color cube, and finally checks if it's in the gray ramp. */
RGB ui_xterm256_idx_to_rgb(uint idx) {
    RGB rgb;
    if (idx > 255)
        idx = 255;
    rgb.r = rgb.g = rgb.b = 0;
    if (idx < 16) {
        rgb.r = std_color[idx].r;
        rgb.g = std_color[idx].g;
        rgb.b = std_color[idx].b;
    } else if (idx >= 16 && idx <= 231) {
        idx -= 16;
        rgb.r = (idx / 36) % 6 * 51;
        rgb.g = (idx / 6) % 6 * 51;
        rgb.b = (idx % 6) * 51;
    } else if (idx >= 232 && idx <= 255) {
        uint gray = (idx - 232) * 11;
        rgb.r = rgb.g = rgb.b = gray;
    }
    return rgb;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_APPLY_GAMMA                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Apply gamma correction to RGB color
    @ingroup color_management
    @param rgb Pointer to RGB color
    @details This function modifies the RGB color in place. It applies gamma
   correction to the RGB color based on the gamma values set in the SIO struct.
   If the color is a shade of gray, it applies the gray gamma correction.
   Otherwise, it applies the individual red, green, and blue gamma corrections.
 */
void ui_apply_gamma(RGB *rgb) {
    if (rgb->r == rgb->g && rgb->r == rgb->b) {
        if (GRAY_GAMMA > 0.0f && GRAY_GAMMA != 1.0f) {
            rgb->r = (int)(pow((rgb->r / 255.0f), 1.0f / GRAY_GAMMA) * 255.0f);
            rgb->g = rgb->r;
            rgb->b = rgb->r;
        }
        return;
    }
    if (rgb->r != 0 && RED_GAMMA > 0.0f && RED_GAMMA != 1.0f)
        rgb->r = (int)(pow((rgb->r / 255.0f), 1.0f / RED_GAMMA) * 255.0f);
    if (rgb->g != 0 && GREEN_GAMMA > 0.0f && GREEN_GAMMA != 1.0f)
        rgb->g = (int)(pow((rgb->g / 255.0f), 1.0f / GREEN_GAMMA) * 255.0f);
    if (rgb->b != 0 && BLUE_GAMMA > 0.0f && BLUE_GAMMA != 1.0f)
        rgb->b = (int)(pow((rgb->b / 255.0f), 1.0f / BLUE_GAMMA) * 255.0f);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ ERROR HANDLING                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ANSWER_YN                                                 │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Accept a single letter answer
    @ingroup error_handling
    @param msg0 First error message line
    @param msg1 Second error message line
    @param msg2 Third error message line
    @param msg3 Fourth error message line
    @return Key code of user command */
int ui_answer_yn(char *msg0, char *msg1, char *msg2, char *msg3) {
    char title[MAXLEN];
    uint line, pos, msg_l, msg0_l, msg1_l, msg2_l, msg3_l;

    if (!f_ncurses_open && f_notcurses_open) {
        fprintf(stderr, _("\n\n%s\n%s\n%s\n%s\n\n"), msg0, msg1, msg2, msg3);
        return 1;
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    msg0_l = strlen(msg0);
    msg1_l = strlen(msg1);
    msg2_l = strlen(msg2);
    msg3_l = strlen(msg3);
    msg_l = max(msg0_l, msg1_l);
    msg_l = max(msg_l, msg2_l);
    msg_l = max(msg_l, msg3_l);
    msg_l = max(msg_l, 50);
    msg_l = min(msg_l, maxx - 4);
    pos = ((maxx - msg_l) - 4) / 2;
    line = (maxy - 6) / 2;
    strnz__cpy(title, _("Notification"), MAXLEN - 1);
    if (ui_tracked_sfc_box(5, msg_l, line, pos, title)) {
        ssnprintf(title, MAXLEN - 1, _("ui_tracked_sfc_box(%d, %d, %d, %d, %s) failed"), 5,
                  msg_l + 2, line, pos, title);
        ui_abend(-1, title);
    }
    UiSurface *sfc = ui_surface[sfc_ptr];
    UiChyron *chyron = ui_new_chyron(sfc, WIN);
    ui_set_chyron_key(chyron, 1, _("F1 Help"), UIKEY_F01);
    ui_set_chyron_key(chyron, 2, _("N - No"), 'n');
    ui_set_chyron_key(chyron, 3, _("Y - Yes"), 'y');
    ui_compile_chyron(chyron);
    UiEvent event;
    ui_display_text(sfc, WIN, 0, 1, msg0);
    ui_display_text(sfc, WIN, 1, 1, msg1);
    ui_display_text(sfc, WIN, 2, 1, msg2);
    ui_display_text(sfc, WIN, 3, 1, msg3);
    ui_display_chyron(sfc, WIN, chyron, 4, chyron->l + 1);
    do {
        ui_curs_set(1);
        event.y = event.x = -1;
        cmd_key = ui_get_event(sfc, WIN, chyron, &event, -1);
        if (event.key == UIKEY_CHAR)
            cmd_key = event.ch;
        ui_curs_set(0);
        if (cmd_key == UIKEY_F01 || cmd_key == 'N' || cmd_key == 'n' || cmd_key == 'Y' || cmd_key == 'y')
            break;
    } while (1);
    ui_cm_surface_destroy(sfc);
    ui_destroy_chyron(chyron);
    return (cmd_key);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_TIMEOUT_PROMPT                                            │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Display a timeout prompt window or print to stderr
    @ingroup error_handling
    @param msg0 First message line
    @param msg1 Second message line
    @param timeout_ms Timeout in milliseconds
    @param timeout_secs Timeout in seconds to add if F10 is pressed
    @return Key code of user command */
int ui_timeout_prompt(char *msg0, char *msg1, uint timeout_ms, uint timeout_secs) {
    char title[MAXLEN];
    uint line, pos, msg_l, msg0_l, msg1_l;
    if (!f_ncurses_open && !f_notcurses_open) {
        fprintf(stderr, "\n\n%s\n", msg0);
        fprintf(stderr, "%s\n", msg1);
        return 1;
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    msg0_l = strlen(msg0);
    msg1_l = strlen(msg1);
    msg_l = max(msg0_l, msg1_l);
    msg_l = max(msg_l, 50);
    msg_l = min(msg_l, maxx - 4);

    pos = ((maxx - msg_l) - 4) / 2;
    line = (maxy - 6) / 2;
    strnz__cpy(title, _("Notification"), MAXLEN - 1);
    if (ui_tracked_sfc_box(5, msg_l, line, pos, title)) {
        ssnprintf(title, MAXLEN - 1, _("ui_tracked_sfc_box(%d, %d, %d, %d, %s) failed"), 5,
                  msg_l + 2, line, pos, title);
        ui_abend(-1, title);
    }
    UiSurface *sfc = ui_surface[sfc_ptr];
    UiChyron *chyron = ui_new_chyron(sfc, WIN);
    ui_set_chyron_key(chyron, 1, _("F1 Help"), UIKEY_F01);
    ui_set_chyron_key(chyron, 9, _("F9 Cancel"), UIKEY_F09);
    ui_set_chyron_key(chyron, 10, _("F10 Continue"), UIKEY_F10);
    ui_compile_chyron(chyron);
    UiEvent event;
    ui_display_text(sfc, WIN, 0, 1, msg0);
    ui_display_text(sfc, WIN, 1, 1, msg1);
    ssnprintf(em3, MAXLEN - 1, _("Timeout in %d seconds"), timeout_ms / 1000);
    ui_display_text(sfc, WIN, 3, 1, em3);
    ui_display_chyron(sfc, WIN, chyron, 4, chyron->l + 1);
    do {
        event.y = event.x = -1;
        cmd_key = ui_get_event(sfc, WIN, chyron, &event, 1000);
        if (event.key == UIKEY_CHAR)
            cmd_key = event.ch;
        if (cmd_key == UIKEY_F09 || cmd_key == 'q' || cmd_key == 'Q' || cmd_key == UIKEY_STREAM_DATA)
            break;
        if (cmd_key == UIKEY_F10)
            timeout_ms += timeout_secs * 1000;
        else
            timeout_ms -= 1000;
        ui_update_timeout_prompt(sfc, WIN, timeout_ms);
    } while (timeout_ms > 0);
    ui_cm_surface_destroy(sfc);
    ui_destroy_chyron(chyron);
    ui_render();
    return cmd_key;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_UPDATE_TIMEOUT_PROMPT                                     │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Update the timeout prompt with the remaining time
    @ingroup error_handling
    @param sfc Pointer to the UiSurface structure
    @param w Window index (WIN or BOX)
    @param timeout_ms Remaining timeout in milliseconds
    @return 0 on success, 1 if not in a curses environment
    @details This function updates the timeout prompt displayed on the specified
   surface and window with the remaining time in seconds. If not in a curses
   environment, it prints the timeout message to stderr.
 */
int ui_update_timeout_prompt(UiSurface *sfc, ss_t w, uint timeout_ms) {
    if (!f_ncurses_open && !f_notcurses_open) {
        fprintf(stderr, _("Timeout in %d seconds\n"), timeout_ms / 1000);
        return 1;
    }
    ssnprintf(em3, MAXLEN - 1, _("%d seconds"), timeout_ms / 1000);
    ui_display_text(sfc, w, 3, 12, em3);
    ui_wclrtoeol(sfc, w);
    ui_render();
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_REGISTER_READ_FD                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Register an external file descriptor for polling
    @ingroup error_handling
    @param fd File descriptor to register
    @param token_id Token ID associated with the file descriptor
    @details This function registers an external file descriptor for polling. It
   adds the file descriptor and its associated token ID to the list of registered
   external file descriptors. If the maximum number of registered file descriptors
   is reached, it does not register the new file descriptor.
 */
void ui_register_read_fd(int fd, int token_id) {
    char tmp_str[MAXLEN];
    if (ui_ctx.ext_nfds < MAX_EXT_FDS) {
        ui_ctx.ext_fds[ui_ctx.ext_nfds] = (ext_fd_reg_t){fd, token_id};
        ui_ctx.ext_nfds++;
        ssnprintf(tmp_str, MAXLEN - 1, "ui_ctx.ext_nfds = %ld", ui_ctx.ext_nfds);
    }
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_UNREGISTER_READ_FD                                        │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Unregister an external file descriptor from polling
    @ingroup error_handling
    @param fd File descriptor to unregister
    @details This function unregisters an external file descriptor from polling.
   It removes the file descriptor and its associated token ID from the list of
   registered external file descriptors. If the file descriptor is not found in
   the list, it does nothing.
 */
void ui_unregister_read_fd(int fd) {
    for (nfds_t i = 0; i < ui_ctx.ext_nfds; i++) {
        if (ui_ctx.ext_fds[i].fd == fd) {
            ui_ctx.ext_fds[i] = ui_ctx.ext_fds[ui_ctx.ext_nfds - 1];
            ui_ctx.ext_nfds--;
            break;
        }
    }
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_POLL_READ_FD                                              │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Poll for input on registered external files
    @ingroup error_handling
    @param timeout_ms Timeout in milliseconds
    @return Token ID of the external file that has input, or 0 if no input
    @details This function polls for input on registered external files. It uses
   the poll() system call to wait for input on the file descriptors of the
   registered external files. If input is available, it returns the token ID of
   the external file that has input. If no input is available within the
   specified timeout, it returns 0. If an error occurs during polling, it
   returns -1.
 */
int ui_poll_read_fd(int timeout_ms) {
    if (timeout_ms <= 0)
        return 0;
    /*╭──────────────────────────────────────────────────────────────╮
      │ POLL FOR INPUT ON REGISTERED EXTERNAL FILES                  │
      ╰──────────────────────────────────────────────────────────────╯*/
    int token_id = 0;
    int reg_idx;
    nfds_t nfds = 0;
    nfds_t ext_start_idx = ui_ctx.ext_nfds;
    struct pollfd fds[1 + MAX_EXT_FDS];
    memset(fds, 0, sizeof(fds));
    for (nfds_t i = 0; i < ui_ctx.ext_nfds; i++) {
        fds[nfds].fd = ui_ctx.ext_fds[i].fd;
        fds[nfds].events = POLLIN; // also POLLERR | POLLHUP | POLLNVAL
        nfds++;
    }
    int poll_rc = poll(fds, nfds, timeout_ms);
    if (poll_rc < 0) {
        if (errno == EINTR)
            return 0;
        return -1;
    }
    if (poll_rc == 0)
        return 0;
    for (nfds_t i = ext_start_idx; i < nfds; i++) {
        if (fds[i].revents & (POLLIN | POLLHUP | POLLERR)) {
            reg_idx = i - ext_start_idx;
            token_id = ui_ctx.ext_fds[reg_idx].token_id;
            return token_id;
        }
    }
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_DISPLAY_ERROR                                             │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Display an error message window or print to stderr
    @ingroup error_handling
    @param msg0 First error message line
    @param msg1 Second error message line
    @param msg2 Third error message line
    @param msg3 Fourth error message line
    @return Key code of user command */
int ui_display_error(char *msg0, char *msg1, char *msg2, char *msg3) {
    char title[MAXLEN];
    uint line = 0, pos = 0, msg_l = 0, msg0_l = 0, msg1_l = 0, msg2_l = 0, msg3_l = 0;
    if (!f_ncurses_open && !f_notcurses_open) {
        fprintf(stderr, "\n\n%s\n", msg0);
        fprintf(stderr, "%s\n", msg1);
        fprintf(stderr, "%s\n", msg2);
        fprintf(stderr, "%s\n\n", msg3);
        return 1;
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    if (msg0 != nullptr)
        msg0_l = strlen(msg0);
    if (msg1 != nullptr)
        msg1_l = strlen(msg1);
    if (msg2 != nullptr)
        msg2_l = strlen(msg2);
    if (msg3 != nullptr)
        msg3_l = strlen(msg3);
    msg_l = max(msg0_l, msg1_l);
    msg_l = max(msg_l, msg2_l);
    msg_l = max(msg_l, msg3_l);
    msg_l = max(msg_l, 50);
    msg_l = min(msg_l, maxx - 4);

    pos = ((maxx - msg_l) - 4) / 2;
    line = (maxy - 6) / 2;
    strnz__cpy(title, _("Notification"), MAXLEN - 1);
    if (ui_tracked_sfc_box(5, msg_l, line, pos, title)) {
        ssnprintf(title, MAXLEN - 1, _("ui_tracked_sfc_box(%d, %d, %d, %d, %s) failed"), 5,
                  msg_l + 2, line, pos, title);
        ui_abend(-1, title);
    }
    UiSurface *sfc = ui_surface[sfc_ptr];
    UiChyron *chyron = ui_new_chyron(sfc, WIN);
    ui_set_chyron_key(chyron, 1, _("F1 Help"), UIKEY_F01);
    ui_set_chyron_key(chyron, 9, _("F9 Cancel"), UIKEY_F09);
    ui_set_chyron_key(chyron, 10, _("F10 Continue"), UIKEY_F10);
    ui_compile_chyron(chyron);
    UiEvent event;
    ui_werase(sfc, WIN);
    ui_display_text(sfc, WIN, 0, 1, msg0);
    ui_display_text(sfc, WIN, 1, 1, msg1);
    ui_display_text(sfc, WIN, 2, 1, msg2);
    ui_display_text(sfc, WIN, 3, 1, msg3);
    ui_display_chyron(sfc, WIN, chyron, 4, chyron->l + 1);
    int ch = 0;
    do {
        event.y = event.x = -1;
        ch = ui_get_event(sfc, WIN, chyron, &event, -1);
        if (event.key == UIKEY_CHAR)
            ch = event.ch;
        if (ch == UIKEY_F09 || ch == UIKEY_F10 || ch == 'q' || ch == 'Q')
            break;
    } while (1);
    ui_cm_surface_destroy(sfc);
    ui_destroy_chyron(chyron);
    return (cmd_key);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_PERROR                                                    │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Display a simple error message window or print to stderr
    @ingroup error_handling
    @param emsg_str Error message string
    @return Key code of user command */
int ui_perror(char *emsg_str) {
    char emsg[MAXLEN];
    unsigned in_key;
    uint line, pos, cols;
    char title[MAXLEN];
    char tmp_str[MAXLEN];
    bool f_xwgetch = true;
    if (emsg_str[0] == '' && emsg_str[1] == 'w') {
        emsg_str += 2;
        f_xwgetch = false;
    }
    strnz__cpy(emsg, emsg_str, 79);
    if (!f_ncurses_open && !f_notcurses_open) {
        fprintf(stderr, "\n%s\n", emsg);
        return 1;
    }
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    cols = strnz(emsg, maxx - 4);
    cols = max(cols, 50);
    pos = (maxx - cols - 4) / 2;
    line = (maxy - 4) / 2;
    strnz__cpy(title, _("Notification"), MAXLEN - 1);
    if (ui_tracked_sfc_box(2, cols, line, pos, title)) {
        ssnprintf(tmp_str, MAXLEN - 1, _("ui_tracked_sfc_box(%d, %d, %d, %d, %s) failed"),
                  4, line, line, pos, title);
        ui_log(ERROR, "%s", tmp_str);
        exit(EXIT_FAILURE);
    }
    UiSurface *sfc = ui_surface[sfc_ptr];
    UiChyron *chyron = ui_new_chyron(sfc, WIN);
    ui_set_chyron_key(chyron, 1, _("F1 Help"), UIKEY_F01);
    ui_set_chyron_key(chyron, 9, _("F9 Cancel"), UIKEY_F09);
    ui_set_chyron_key(chyron, 10, _("F10 Continue"), UIKEY_F10);
    ui_compile_chyron(chyron);
    UiEvent event;
    ui_bkgd(sfc, WIN, &cell_nt);
    ui_werase(sfc, WIN);
    ui_display_text(sfc, WIN, 0, 1, emsg_str);
    ui_display_chyron(sfc, WIN, chyron, 1, chyron->l + 1);
    if (f_xwgetch) {
        event.y = event.x = -1;
        in_key = ui_get_event(sfc, WIN, chyron, &event, -1);
        if (event.key == UIKEY_CHAR)
            cmd_key = event.ch;
    } else {
        in_key = UIKEY_F10;
    }
    ui_destroy_chyron(chyron);
    ui_cm_surface_destroy(sfc);
    return (in_key);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ACTION_DISPOSITION                                        │ ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Display a simple action disposition message window or print to stderr
    @ingroup error_handling
    @param title Window title
    @param action_str Action description string
    @return true if successful */
bool ui_action_disposition(char *title, char *action_str) {
    uint len;
    uint line, col;

    if (!f_ncurses_open && !f_notcurses_open) {
        fprintf(stderr, "\n%s\n", title);
        fprintf(stderr, "%s\n", action_str);
        return true;
    }
    len = max(strlen(title), strlen(action_str));
    uint maxy, maxx;
    ui_get_screen_size(&maxy, &maxx);
    col = (maxx - len - 4) / 2;
    line = (maxy - 4) / 2;
    if (ui_tracked_sfc_box(2, len, line, col, title)) {
        ssnprintf(em0, MAXLEN - 1, _("ui_tracked_sfc_box(%d, %d, %d, %d, %s) failed"), 4,
                  line, line, col, title);
        ui_perror(em0);
    }
    UiSurface *sfc = ui_surface[sfc_ptr];
    UiChyron *chyron = ui_new_chyron(sfc, WIN);
    ui_set_chyron_key(chyron, 10, _("F10 Continue"), UIKEY_F10);
    ui_compile_chyron(chyron);
    UiEvent event;
    ui_display_text(sfc, WIN, 0, 1, action_str);
    ui_display_chyron(sfc, WIN, chyron, 1, 0);
    event.y = event.x = -1;
    cmd_key = ui_get_event(sfc, WIN, chyron, &event, -1);
    if (event.key == UIKEY_CHAR)
        cmd_key = event.ch;
    ui_cm_surface_destroy(sfc);
    ui_destroy_chyron(chyron);
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ LOGGING                                                      │
  ╰──────────────────────────────────────────────────────────────╯*/
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_ISO_8601_TIMESTAMP                                        │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Generate an ISO 8601 timestamp string
    @ingroup logging
    @param buf Buffer to store the timestamp string
    @param n Size of the buffer
    @param local If true, use local time; if false, use UTC
    @return Pointer to the buffer containing the timestamp string */
char *ui_iso8601_timestamp(char *buf, size_t n, bool local) {
    if (buf == NULL)
        return NULL;
    time_t t = time(NULL);
    struct tm *tp = local ? localtime(&t) : gmtime(&t);
    if (local) {
        strftime(buf, n, _("%Y-%m-%dT%H:%M:%S%z"), tp);
    } else {
        strftime(buf, n, _("%Y-%m-%dT%H:%M:%SZ"), tp);
    }
    return buf;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_SUB_SURFACE_STR                                           │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Get string representation of sub-surface type
    @ingroup logging
    @param w Sub-surface type (ss_t)
    @return String representation of the sub-surface type */
const char *ui_sub_surface_str(ss_t w) {
    if (w < BOX || w >= SUB_SFC_MAX)
        return _("unknown");
    return ss_n[w];
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_OPEN_LOG                                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Open the log file for writing
    @ingroup logging
    @return FILE pointer to the opened log file */
int ui_open_log() {
    if (ui_log_ctx.fd == -1) {
        char *user = getenv("USER");
        time_t t = time(NULL);
        struct tm tp;
        localtime_r(&t, &tp);
        char time_s[16];
        strftime(time_s, 100, "%Y%m%d%H%M%S", &tp);
        ssnprintf(ui_log_ctx.file_spec, MAXLEN - 1, "/tmp/%s_ui_%s.log", user, time_s);
        ui_log_ctx.fd = open(ui_log_ctx.file_spec, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (ui_log_ctx.fd == -1) {
            ssnprintf(em0, MAXLEN - 1, _("Failed to open log file: %s"), ui_log_ctx.file_spec);
            ssnprintf(em1, MAXLEN - 1, _("Error: %s"), strerror(errno));
            ssnprintf(em2, MAXLEN - 1, "%s: line: %d", __FILE__, __LINE__ - 4);
            ssnprintf(em3, MAXLEN - 1, _("remedy: delete %s and try again"), ui_log_ctx.file_spec);
            fprintf(stderr, "%s\n%s\n%s\n%s\n", em0, em1, em2, em3);
            exit(EXIT_FAILURE);
        }
    }
    char ttyname[MAXLEN];
    char cmenu_user[MAXLEN];
    char *p = getenv(_("USER"));
    strnz__cpy(cmenu_user, p, MAXLEN - 1);
    if (ttyname_r(STDERR_FILENO, ttyname, sizeof(ttyname)) == 0)
        strnz__cpy(em0, ttyname, MAXLEN - 1);
    ssnprintf(em0, MAXLEN - 1, _("Ui_Log started by user '%s' on terminal '%s'"), cmenu_user, ttyname);
    ui_log(INFO, "%s:", em0);
    return ui_log_ctx.fd;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_LOG_WRITE                                                 │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Write a log message to the log file
    @ingroup logging
    @param level Log level (DEBUG, INFO, WARNING, ERROR)
    @param file Source file name
    @param func Function name
    @param line Line number
    @param fmt Format string for the log message
    @param ... Additional arguments for the format string
    @details This function writes a log message to the log file. It checks if the
   log file is open and if it exceeds the maximum size. If the log file is closed,
   it renames it with a ".closed" suffix and opens a new log file. The log message
   includes a timestamp, log level, source file, function name, and line number.
 */
void ui_log_write(const UiLogLevel level, const char *file, const char *func, const int line, const char *fmt, ...) {
    UiLogLevel safe_level = (level >= LOG_LEVEL_COUNT) ? INFO : level;
    struct stat st;
    if (ui_log_ctx.fd == -1 || (stat(ui_log_ctx.file_spec, &st) == 0 && st.st_size >= MAX_LOG_SIZE)) {
        if (ui_log_ctx.fd != -1) {
            close(ui_log_ctx.fd);
            ui_log_ctx.fd = -1;
        }
        char old_archive[MAXLEN];
        strnz__cpy(old_archive, ui_log_ctx.file_spec, MAXLEN - 1);
        strnz__cat(old_archive, ".closed", MAXLEN - 1);
        rename(ui_log_ctx.file_spec, old_archive);
        ui_log_ctx.fd = ui_open_log();
    }
    char log_buffer[MAX_LOG_REC_LEN];
    int offset = 0;
    int written = snprintf(log_buffer + offset, sizeof(log_buffer) - offset, "[%s]%s[%s]%s<%s:%s:%d> ",
                           ui_iso8601_timestamp(ui_log_ctx.timestamp, sizeof(ui_log_ctx.timestamp), ui_log_ctx.localtime),
                           ui_log_ctx.color[safe_level],
                           ui_log_ctx.level[safe_level],
                           ANSI_RESET,
                           file, func, line);
    if (written > 0)
        offset += written;
    va_list args;
    va_start(args, fmt);
    written = vsnprintf(log_buffer + offset, sizeof(log_buffer) - offset, fmt, args);
    va_end(args);
    if (written > 0)
        offset += written;
    if (offset < (int)sizeof(log_buffer) - 2) {
        log_buffer[offset++] = '\n';
        log_buffer[offset] = '\0';
    } else {
        log_buffer[sizeof(log_buffer) - 2] = '\n';
        log_buffer[sizeof(log_buffer) - 1] = '\0';
        offset = sizeof(log_buffer) - 1;
    }
    // Atomic if log_buffer <= 4096 bytes
    if (write(ui_log_ctx.fd, log_buffer, offset) == -1) {
        perror("Failed to write atomic log record");
    }
}
/*╭──────────────────────────────────────────────────────────────╮
  │ FORMATTING                                                   │
  ╰──────────────────────────────────────────────────────────────╯*/
/*╭──────────────────────────────────────────────────────────────╮
  │ UI_PARSE_ANSI                                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Parse ANSI escape sequences for color and attributes
    @ingroup formatting
    @param ansi_str ANSI escape sequence string
    @param attrs Pointer to attribute variable to be updated
    @param cpx Pointer to color pair index to be updated
    @details This function parses an ANSI escape sequence string (e.g., _("\033[31;1m"))
   and updates the provided attribute and color pair index accordingly. It handles
   standard colors, extended colors, and text attributes like bold, underline, etc.
 */
void ui_parse_ansi(char *ansi_str, attr_t *attrs, uint *cpx) {
    char *tok;
    char t0, t1;
    char tstr[3];
    uint len, x_idx;
    uint fg, bg;
    uint fg_clr, bg_clr;
    char *ansi_p = ansi_str + 2;
    ui_pair_content(*cpx, &fg_clr, &bg_clr);
    bool f_rgb = false;
    fg = fg_clr;
    bg = bg_clr;
    RGB rgb;
    tok = strtok((char *)ansi_p, ";m");
    bool a_toi_error = false;
    while (1) {
        if (tok == nullptr || *tok == '\0')
            break;
        len = strlen(tok);
        if (len == 2) {
            t0 = tok[0];
            t1 = tok[1];
            if (t0 == '3' || t0 == '4') {
                if (t1 == '8') {
                    tok = strtok(nullptr, ";m");
                    if (tok != nullptr) {
                        if (*tok == '5') {
                            tok = strtok(nullptr, ";m");
                            if (tok != nullptr) {
                                x_idx = a_toi(tok, &a_toi_error);
                                rgb = ui_xterm256_idx_to_rgb(x_idx);
                                f_rgb = true;
                            }
                        } else if (*tok == '2') {
                            tok = strtok(nullptr, ";m");
                            if (tok != nullptr) {
                                rgb.r = a_toi(tok, &a_toi_error);
                                tok = strtok(nullptr, ";m");
                                if (tok != nullptr) {
                                    rgb.g = a_toi(tok, &a_toi_error);
                                    tok = strtok(nullptr, ";m");
                                    if (tok != nullptr) {
                                        rgb.b = a_toi(tok, &a_toi_error);
                                        f_rgb = true;
                                    }
                                }
                            }
                        }
                    }
                    if (f_rgb) {
                        if (t0 == '3')
                            fg_clr = ui_color_from_rgb(&rgb);
                        else if (t0 == '4')
                            bg_clr = ui_color_from_rgb(&rgb);
                    }
                } else if (t1 == '9') {
                    if (t0 == '3')
                        fg_clr = CLR_NT_FG;
                    else if (t0 == '4')
                        bg_clr = CLR_NT_BG;
                } else if (t1 >= '0' && t1 <= '7') {
                    if (t0 == '3') {
                        tstr[0] = t1;
                        tstr[1] = '\0';
                        x_idx = a_toi(tstr, &a_toi_error);
                        rgb = ui_xterm256_idx_to_rgb(x_idx);
                        fg_clr = ui_color_from_rgb(&rgb);
                    } else if (t0 == '4') {
                        tstr[0] = t1;
                        tstr[1] = '\0';
                        x_idx = a_toi(tstr, &a_toi_error);
                        rgb = ui_xterm256_idx_to_rgb(x_idx);
                        bg_clr = ui_color_from_rgb(&rgb);
                    }
                }
            } else if (t0 == '0') {
                *tok = t1;
                len = 1;
            }
        }
        if (len == 1) {
            if (*tok == '0') {
                *attrs = WA_NORMAL;
                fg_clr = CLR_NT_FG;
                bg_clr = CLR_NT_BG;
            } else {
                switch (a_toi(tok, &a_toi_error)) {
                case 1:
                    *attrs |= WA_BOLD;
                    break;
                case 2:
                    *attrs |= WA_DIM;
                    break;
                case 3:
                    *attrs |= WA_ITALIC;
                    break;
                case 4:
                    *attrs |= WA_UNDERLINE;
                    break;
                case 5:
                    *attrs |= WA_BLINK;
                    break;
                case 7:
                    *attrs |= WA_REVERSE;
                    break;
                case 8:
                    *attrs |= WA_INVIS;
                    break;
                default:
                    break;
                }
            }
        } else if (len == 0) {
            *attrs = WA_NORMAL;
            fg_clr = CLR_NT_FG;
            bg_clr = CLR_NT_BG;
        }
        tok = strtok(nullptr, ";m");
    }
    if (!a_toi_error && (fg_clr != fg || bg_clr != bg))
        *cpx = ui_add_pair(fg_clr, bg_clr);
    return;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ IS_HEX_STR                                                   │
  ╰──────────────────────────────────────────────────────────────╯*/
/*
    @brief Check if a string is a valid hexadecimal string
    @ingroup formatting
    @param str Input string to check
    @param len Length of the input string
    @return true if the string is a valid hexadecimal string, false otherwise */
bool is_hex_str(char *str, uint len) {
    char *s = str;
    char *e;
    if (s == NULL || *s == '\0')
        return false;
    e = (s + len + 1);
    while (s < e && *s != '\0') {
        if (!isxdigit(*s)) {
            return false;
        }
        s++;
    }
    if ((uint)(s - str) != len)
        return false;
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ UNSTR_HEX_CLR                                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/**
    @brief Validate and copy a hexadecimal color string
    @ingroup color_management
    @param dst Destination buffer to copy the validated string
    @param str Input string to validate and copy
    @return true if the input string is a valid hexadecimal color string, false otherwise */
bool unstr_hex_clr(char *dst, char *str) {
    char *s = str;
    char *e;
    char *d;
    if (s == NULL || *s == '\0')
        return false;
    if (*s != '#')
        return false;
    d = dst;
    *d++ = *s++;
    e = (s + 6);
    while (s < e && *s != '\0') {
        if (!isxdigit(*s)) {
            return false;
        }
        *d++ = *s++;
    }
    *d = '\0';
    if ((uint)(s - str) != 7)
        return false;
    return true;
}
