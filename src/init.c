/** init.c
    Initialization for Menu Application Programs
    C-Menu - A User Interface Toolkit
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */

/**
   @defgroup init C-Menu Initialization
   @brief Capture Data from the Environment, Command Line, and
   Configuration File and Populate the Init and SIO Data Structures
   @verbatim
       SIO   Struct for screen I/O settings (colors, gamma, etc.)
       Init  Struct for application settings (file paths, commands, flags, etc.)
   @endverbatim
 */

#define _GNU_SOURCE
#include <argp.h>
#include <common.h>
#include <locale.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

typedef enum {
    BG = 257,
    FG,
    BOX_FG,
    BOX_BG,
    IND_FG,
    IND_BG,
    BRACKETS_FG,
    BRACKETS_BG,
    FILL_CHAR_FG,
    FILL_CHAR_BG,
    NT_FG,
    NT_BG,
    NT_REV_FG,
    NT_REV_BG,
    NT_HL_FG,
    NT_HL_BG,
    NT_HL_REV_FG,
    NT_HL_REV_BG,
    TITLE_FG,
    TITLE_BG,
    LN_FG,
    LN_BG,
    CMDLN_FG,
    CMDLN_BG,
    RAN_FG,
    RAN_BG,
    BORDER,
    XBBLACK,
    XBBLUE,
    XBCYAN,
    XBGREEN,
    XBLACK,
    XBLUE,
    XBMAGENTA,
    XBRED,
    XBWHITE,
    XBYELLOW,
    XCYAN,
    CM_EDITOR,
    XGREEN,
    XMAGENTA,
    XRED,
    XWHITE,
    XYELLOW,
    GM_BLUE,
    GM_GRAY,
    GM_GREEN,
    GM_RED,
    MAPP_DATA,
    MAPP_HELP,
    MAPP_HOME,
    MAPP_MSRC,
    MAPP_USER,
    MAPP_SPEC,
    HELP_SPEC,
    MAPP_THEME,
    END_INIT_VARS
} InitVariables;

bool f_write_config = false;
int write_config(Init *init);
void display_version();

// Init *init = nullptr;
void mapp_initialization(Init *, int, char **);
void zero_opt_args(Init *);
int process_config_files(Init *);
int process_config_file(char *, Init *);
int parse_opt_args(Init *, int, char **);
void opt_prt_char(const char *o, const char *name, const char *value);
void opt_prt_str(const char *o, const char *name, const char *value);
void opt_prt_int(const char *o, const char *name, int value);
void opt_prt_double(const char *o, const char *name, double value);
void opt_prt_bool(const char *o, const char *name, bool value);

bool derive_file_spec(char *, char *, char *);
void print_argp_doc(FILE *, char *, char *);
int executor = 0;

const char *argp_program_version = CM_VERSION;
const char *argp_program_bug_address = "billxwaller@gmail.com";
static char doc[] = _("C-Menu - User Interface Toolkit");
static char args_doc[] = _("[INPUT] [OUTPUT] [HELP] [ARG4] [ARG5]");
// const int opt_doc_col = 33;

static struct argp_option options[] = {
    {"f_write_config", 'W', 0, OPTION_ARG_OPTIONAL, "write configuration", 0},
    {"minitrc", 'a', "file_spec", 0, "configuration file spec", 1},
    {"parent_cmd", 'k', 0, 0, "parent command", 1},
    {"begx", 'X', "number", 0, "begin on column", 2},
    {"begy", 'Y', "number", 0, "begin on line", 2},
    {"cols", 'C', "number", 0, "width in columns", 2},
    {"lines", 'L', "number", 0, "height in lines", 2},
    {"title", 'T', "text", 0, "Window title", 2},
    {"out_spec", 'o', "file_spec", 0, "output file spec", 3},
    {"cmd", 'c', "file_spec", 0, "view cmd, first file", 3},
    {"cmd_all", 'A', "file_spec", 0, "view cmd, all files", 3},
    {"help_spec", 'H', "file_spec", 0, "help file spec", 3},
    {"in_spec", 'i', "file_spec", 0, "input file spec", 3},
    {"log_level", 'l', "text", 0, "FATAL, ERROR, WARN, INFO, VERBOSE, DEBUG", 3},
    {"mapp_spec", 'd', "file_spec", 0, "description file spec", 3},
    {"provider_cmd", 'S', "file_spec", 0, "execute provider of piped input", 3},
    {"receiver_cmd", 'R', "file_spec", 0, "execute receiver of piped output", 3},
    {"select_max", 'n', "number", 0, "number of selections", 5},
    {"f_erase_remainder", 'e', "bool", OPTION_ARG_OPTIONAL, "erase remainder of line on enter", 5},
    {"f_strip_ansi", 'j', "bool", OPTION_ARG_OPTIONAL, "always strip ansi when writing", 5},
    {"f_multiple_cmd_args", 'M', "bool", OPTION_ARG_OPTIONAL, "allow multiple command arguments", 5},
    {"f_read_theme", 'r', "bool", OPTION_ARG_OPTIONAL, "read and process theme file", 5},
    {"f_squeeze", 's', "bool", OPTION_ARG_OPTIONAL, "squeeze multiple blank lines", 5},
    {"f_ignore_case", 'x', "bool", OPTION_ARG_OPTIONAL, "ignore case in search", 5},
    {"p_view_files", 'v', "bool", OPTION_ARG_OPTIONAL, "File View in Pick", 5},
    {"wrap", 'w', "bool", OPTION_ARG_OPTIONAL, "view wrap lines", 5},
    {"f_ln", 'N', "bool", OPTION_ARG_OPTIONAL, "line numbers in view", 5},
    {"fill_char", 'f', "char", 0, "field fill_char (_,.,empty)", 5},
    {"brackets", 'u', "text", 0, "brackets around fields ([]{}<>)", 5},
    {"editor", CM_EDITOR, "text", 0, "default editor", 5},
    {"tab_stop", 't', "number", 0, "number of spaces per tab (4)", 5},
    {"timeout_secs", 'Z', "text", 0, "seconds to wait for input", 3},
    {"h_shift", 'z', "number", 0, "horizontal shift width (16)", 5},
    {"border", 'b', "text", 0, "single, rounded, double, heavy, none", 5},
    {"bg", BG, "hex_clr", 0, "Terminal (stdscr) background (#000000)", 6},
    {"fg", FG, "hex_clr", 0, "Terminal (stdscr) foreground (#d0d0d0)", 6},
    {"box_fg", BOX_FG, "hex_clr", 0, "box foreground (#d0d0d0)", 6},
    {"box_bg", BOX_BG, "hex_clr", 0, "box background (#000000)", 6},
    {"ind_fg", IND_FG, "hex_clr", 0, "indicator foreground (#d0d0d0)", 6},
    {"ind_bg", IND_BG, "hex_clr", 0, "indicator background (#000000)", 6},
    {"brackets_fg", BRACKETS_FG, "hex_clr", 0, "brackets foreground (#d0d0d0)", 6},
    {"brackets_bg", BRACKETS_BG, "hex_clr", 0, "brackets background (#000000)", 6},
    {"fill_char_fg", FILL_CHAR_FG, "hex_clr", 0, "fill character foreground (#d0d0d0)", 6},
    {"fill_char_bg", FILL_CHAR_BG, "hex_clr", 0, "fill character background (#000000)", 6},
    {"nt_fg", NT_FG, "hex_clr", 0, "normal foreground (#d0d0d0)", 6},
    {"nt_bg", NT_BG, "hex_clr", 0, "normal background (#000000)", 6},
    {"nt_rev_fg", NT_REV_FG, "hex_clr", 0, "normal reverse foreground (#000000)", 6},
    {"nt_rev_bg", NT_REV_BG, "hex_clr", 0, "normal reverse background (#d0d0d0)", 6},
    {"nt_hl_fg", NT_HL_FG, "hex_clr", 0, "normal highlight foreground (#ffffff)", 6},
    {"nt_hl_bg", NT_HL_BG, "hex_clr", 0, "normal highlight background (#000000)", 6},
    {"nt_hl_rev_fg", NT_HL_REV_FG, "hex_clr", 0, "normal highlight reverse foreground (#f00000)", 6},
    {"nt_hl_rev_bg", NT_HL_REV_BG, "hex_clr", 0, "normal highlight reverse background (#d0d0d0)", 6},
    {"ln_fg", LN_FG, "hex_clr", 0, "line number foreground (#0000b0)", 6},
    {"ln_bg", LN_BG, "hex_clr", 0, "line number background (#202020)", 6},
    {"cmdln_fg", CMDLN_FG, "hex_clr", 0, "line number foreground (#0000b0)", 6},
    {"cmdln_bg", CMDLN_BG, "hex_clr", 0, "line number background (#202020)", 6},
    {"title_fg", TITLE_FG, "hex_clr", 0, "title foreground (#d0d0d0)", 6},
    {"title_bg", TITLE_BG, "hex_clr", 0, "title background (#000000)", 6},
    {"ran_fg", RAN_FG, "hex_clr", 0, "ran foreground (#d0d0d0)", 6},
    {"ran_bg", RAN_BG, "hex_clr", 0, "ran background (#000000)", 6},
    {"blue_gamma", GM_BLUE, "float", 0, "blue_gamma (1.2)", 7},
    {"gray_gamma", GM_GRAY, "float", 0, "gray gamma (1.2)", 7},
    {"green_gamma", GM_GREEN, "float", 0, "green gamma (1.2)", 7},
    {"red_gamma", GM_RED, "float", 0, "red gamma (View)", 7},
    {"black", XBLACK, "hex_clr", 0, "black (#000000)", 8},
    {"red", XRED, "hex_clr", 0, "red (#bf0000)", 8},
    {"green", XGREEN, "hex_clr", 0, "green (#00cf00)", 8},
    {"yellow", XYELLOW, "hex_clr", 0, "yellow (#efbf00)", 8},
    {"blue", XBLUE, "hex_clr", 0, "blue (#0000FF)", 8},
    {"magenta", XMAGENTA, "hex_clr", 0, "magenta (#9f009f)", 8},
    {"cyan", XCYAN, "hex_clr", 0, "cyan (#00dfdf)", 8},
    {"white", XWHITE, "hex_clr", 0, "white (#d0d0d0)", 8},
    {"bblack", XBBLACK, "hex_clr", 0, "bright black (#7f7f7f)", 8},
    {"bred", XBRED, "hex_clr", 0, "bright red (#FF3737)", 8},
    {"bgreen", XBGREEN, "hex_clr", 0, "bright green (#00FF7f)", 8},
    {"byellow", XBYELLOW, "hex_clr", 0, "bright yellow (#FFeF00)", 8},
    {"bblue", XBBLUE, "hex_clr", 0, "bright blue (#00cfFF)", 8},
    {"bmagenta", XMAGENTA, "hex_clr", 0, "bright magenta (#FF00FF)", 8},
    {"bcyan", XBCYAN, "hex_clr", 0, "bright cyan (#00FFFF)", 8},
    {"bwhite", XBWHITE, "hex_clr", 0, "bright white (#FFFFFF)", 8},
    {"mapp_data", MAPP_DATA, "directory", 0, "data directory", 9},
    {"mapp_help", MAPP_HELP, "directory", 0, "help directory", 9},
    {"mapp_home", MAPP_HOME, "directory", 0, "home directory", 9},
    {"mapp_msrc", MAPP_MSRC, "directory", 0, "source directory", 9},
    {"mapp_user", MAPP_USER, "directory", 0, "user directory", 9},
    {"mapp_theme", MAPP_THEME, "file", 0, "default theme file", 9},
    {0},
};

static error_t
parse_opt(int key, char *arg, struct argp_state *state) {
    Init *init = state->input;
    SIO *sio = init->sio;
    switch (key) {
    case 'W':
        f_write_config = true;
        break;
    case 'a':
        strnz__cpy(init->minitrc, arg, MAXLEN - 1);
        break;
    case 'k':
        strnz__cpy(init->parent_cmd, arg, MAXLEN - 1);
        break;
    case 'C':
        init->cols = atoi(arg);
        break;
    case 'L':
        init->lines = atoi(arg);
        break;
    case 'T':
        strnz__cpy(init->title, arg, MAXLEN - 1);
        break;
    case 'X':
        init->begx = atoi(arg);
        break;
    case 'Y':
        init->begy = atoi(arg);
        break;
    case 'A':
        strnz__cpy(init->cmd_all, arg, MAXLEN - 1);
        break;
    case 'c':
        strnz__cpy(init->cmd, arg, MAXLEN - 1);
        break;
    case 'd':
        strnz__cpy(init->mapp_spec, arg, MAXLEN - 1);
        break;
    case 'H':
        strnz__cpy(init->help_spec, arg, MAXLEN - 1);
        break;
    case 'i':
        strnz__cpy(init->in_spec, arg, MAXLEN - 1);
        break;
    case 'l':
        str_to_upper(arg);
        if (!strcmp(arg, "SILENT"))
            init->log_min_level = SILENT;
        else if (!strcmp(arg, "DEBUG"))
            init->log_min_level = DEBUG;
        else if (!strcmp(arg, "INFO"))
            init->log_min_level = INFO;
        else if (!strcmp(arg, "WARN"))
            init->log_min_level = WARN;
        else if (!strcmp(arg, "ERROR"))
            init->log_min_level = ERROR;
        else if (!strcmp(arg, "FATAL"))
            init->log_min_level = FATAL;
        else
            init->log_min_level = SILENT;
        break;
    case 'o':
        strnz__cpy(init->out_spec, arg, MAXLEN - 1);
        break;
    case 'R':
        strnz__cpy(init->receiver_cmd, arg, MAXLEN - 1);
        break;
    case 'S':
        strnz__cpy(init->provider_cmd, arg, MAXLEN - 1);
        break;
    case 'e':
        init->f_erase_remainder = true;
        break;
    case 'f':
        strnz__cpy(init->fill_char, arg, 1);
        break;
    case 'j':
        init->f_strip_ansi = true;
        break;
    case 'M':
        init->f_multiple_cmd_args = true;
        break;
    case 'n':
        init->select_max = atoi(arg);
        break;
    case 'N':
        if (arg)
            init->f_ln = str_to_bool(arg);
        if (arg && arg[0] == 't')
            init->f_ln = true;
        else if (arg && arg[0] == 'f')
            init->f_ln = false;
        else
            init->f_ln = true;
        break;
    case 'r':
        init->f_read_theme = true;
        break;
    case 's':
        init->f_squeeze = true;
        break;
    case 't':
        init->tab_stop = atoi(arg);
        if (init->tab_stop < 1)
            init->tab_stop = 1;
        break;
    case 'Z':
        init->timeout_secs = atoi(arg);
        break;
    case 'z':
        init->h_shift = atoi(arg);
        if (init->h_shift < 1)
            init->h_shift = 1;
        break;
    case 'u':
        strnz__cpy(init->brackets, arg, 2);
        break;
    case 'w':
        if (arg && arg[0] == 't')
            init->wrap = true;
        else if (arg && arg[0] == 'f')
            init->wrap = false;
        else
            init->wrap = true;
        break;
    case 'v':
        init->p_view_files = true;
        if (arg)
            init->p_view_files = str_to_bool(arg);
        break;
    case BG:
        sscanf(arg, "#%06x", &sio->bg);
        break;
    case FG:
        sscanf(arg, "#%06x", &sio->fg);
        break;
    case BORDER:
        char c = arg[0];
        if (c == 'r' || c == 'R')
            sio->border = 'r';
        else if (c == 's' || c == 'S')
            sio->border = 's';
        else if (c == 'd' || c == 'D')
            sio->border = 'd';
        else if (c == 'h' || c == 'H')
            sio->border = 'h';
        else
            sio->border = 'n';
        break;
    case BOX_FG:
        sscanf(arg, "#%06x", &sio->box_fg);
        break;
    case BOX_BG:
        sscanf(arg, "#%06x", &sio->box_bg);
        break;
    case IND_FG:
        sscanf(arg, "#%06x", &sio->ind_fg);
        break;
    case IND_BG:
        sscanf(arg, "#%06x", &sio->ind_bg);
        break;
    case BRACKETS_FG:
        sscanf(arg, "#%06x", &sio->brackets_fg);
        break;
    case BRACKETS_BG:
        sscanf(arg, "#%06x", &sio->brackets_bg);
        break;
    case FILL_CHAR_FG:
        sscanf(arg, "#%06x", &sio->fill_char_fg);
        break;
    case FILL_CHAR_BG:
        sscanf(arg, "#%06x", &sio->fill_char_bg);
        break;
    case NT_FG:
        sscanf(arg, "#%06x", &sio->nt_fg);
        break;
    case NT_BG:
        sscanf(arg, "#%06x", &sio->nt_bg);
        break;
    case NT_REV_FG:
        sscanf(arg, "#%06x", &sio->nt_rev_fg);
        break;
    case NT_REV_BG:
        sscanf(arg, "#%06x", &sio->nt_rev_bg);
        break;
    case NT_HL_FG:
        sscanf(arg, "#%06x", &sio->nt_hl_fg);
        break;
    case NT_HL_BG:
        sscanf(arg, "#%06x", &sio->nt_hl_bg);
        break;
    case NT_HL_REV_FG:
        sscanf(arg, "#%06x", &sio->nt_hl_rev_fg);
        break;
    case NT_HL_REV_BG:
        sscanf(arg, "#%06x", &sio->nt_hl_rev_bg);
        break;
    case TITLE_FG:
        sscanf(arg, "#%06x", &sio->title_fg);
        break;
    case TITLE_BG:
        sscanf(arg, "#%06x", &sio->title_bg);
        break;
    case LN_FG:
        sscanf(arg, "#%06x", &sio->ln_fg);
        break;
    case LN_BG:
        sscanf(arg, "#%06x", &sio->ln_bg);
        break;
    case CMDLN_FG:
        sscanf(arg, "#%06x", &sio->cmdln_fg);
        break;
    case CMDLN_BG:
        sscanf(arg, "#%06x", &sio->cmdln_bg);
        break;
    case RAN_FG:
        sscanf(arg, "#%06x", &sio->ran_fg);
        break;
    case RAN_BG:
        sscanf(arg, "#%06x", &sio->ran_bg);
        break;
    case GM_BLUE:
        sio->blue_gamma = str_to_double(arg);
        break;
    case GM_GRAY:
        sio->gray_gamma = str_to_double(arg);
        break;
    case GM_GREEN:
        sio->green_gamma = str_to_double(arg);
        break;
    case GM_RED:
        sio->red_gamma = str_to_double(arg);
        break;
    case MAPP_USER:
        strnz__cpy(init->mapp_user, arg, MAXLEN - 1);
        break;
    case MAPP_DATA:
        strnz__cpy(init->mapp_data, arg, MAXLEN - 1);
        break;
    case MAPP_HELP:
        strnz__cpy(init->mapp_help, arg, MAXLEN - 1);
        break;
    case MAPP_HOME:
        strnz__cpy(init->mapp_home, arg, MAXLEN - 1);
        break;
    case MAPP_MSRC:
        strnz__cpy(init->mapp_msrc, arg, MAXLEN - 1);
        break;
    case MAPP_SPEC:
        strnz__cpy(init->mapp_spec, arg, MAXLEN - 1);
        break;
    case HELP_SPEC:
        strnz__cpy(init->help_spec, arg, MAXLEN - 1);
        break;
    case MAPP_THEME:
        strnz__cpy(init->mapp_theme, arg, MAXLEN - 1);
        break;
    case ARGP_KEY_ARG:
        if (state->arg_num >= 35)
            argp_usage(state);
        init->argv[state->arg_num] = strdup(arg);
        break;
    case ARGP_KEY_END:
        init->argc = state->arg_num;
        init->argv[state->arg_num + 1] = nullptr;
        break;
    default:
        return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

static struct argp argp = {options, parse_opt, args_doc, doc,
                           nullptr, nullptr, nullptr};

/*╭──────────────────────────────────────────────────────────────╮
  │ MAPP_INITIALIZATION                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Main initialization function for MAPP - Menu Application
    @ingroup init
    @param init - pointer to Init struct to be initialized
    @param argc - argument count from main()
    @param argv - argument vector from main()
    @code
    1. Read environment variables and set defaults
    2. Parse configuration file
    3. Parse command-line options
    4. Set up SIO struct with colors and other settings
    5. Handle special options like help and version
    @endcode
 */
void mapp_initialization(Init *init, int argc, char **argv) {
    char term[MAXLEN];
    char tmp_str[MAXLEN];
    char *e;
    setlocale(LC_ALL, "en_US.UTF-8");

    init->sio = (SIO *)calloc(1, sizeof(SIO));
    if (!init->sio) {
        ui_perror(_("calloc init->sio failed"));
        exit(EXIT_FAILURE);
    }
    SIO *sio = init->sio;
    if (!init) {
        ssnprintf(tmp_str, sizeof(tmp_str), "%s",
                  _("init struct not allocated on entry"));
        ui_abend(-1, tmp_str);
        exit(-1);
    }
    e = getenv("CMENU_HOME");
    if (!e || *e == '\0')
        strnz__cpy(init->mapp_home, "~/menuapp", MAXLEN);
    else
        strnz__cpy(init->mapp_home, e, MAXLEN);

    if (init->mapp_home[0] != '\0') {
        expand_tilde(init->mapp_home, MAXLEN - 1);
        if (!verify_dir(init->mapp_home, R_OK))
            ui_abend(-1, _("MAPP_HOME directory invalid"));
    }
    // CMENU_RC should be an absolute path
    e = getenv("CMENU_RC");
    if (!e || *e == '\0') {
        strnz__cpy(init->minitrc, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->minitrc, "/.minitrc", MAXLEN);
    } else
        strnz__cpy(init->minitrc, e, MAXLEN);
    if (init->mapp_user[0] == '\0') {
        strnz__cpy(init->mapp_user, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->mapp_user, "/user", MAXLEN - 1);
    }
    if (init->mapp_theme[0] == '\0') {
        strnz__cpy(init->mapp_theme, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->mapp_theme, "/themes/default", MAXLEN - 1);
    }
    if (init->mapp_msrc[0] == '\0') {
        strnz__cpy(init->mapp_msrc, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->mapp_msrc, "/msrc", MAXLEN - 1);
    }
    if (init->mapp_data[0] == '\0') {
        strnz__cpy(init->mapp_data, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->mapp_data, "/data", MAXLEN - 1);
    }
    if (init->mapp_help[0] == '\0') {
        strnz__cpy(init->mapp_help, init->mapp_home, MAXLEN - 1);
        strnz__cat(init->mapp_help, "/help", MAXLEN - 1);
    }
    init->mapp_spec[0] = '\0'; /**< menu specification file */
    // Set default colors and settings in SIO struct
    // These can be overridden by the config file or command-line options
    // Included here to ensure SIO has valid defaults even if config parsing fails

    sio->border = 'r'; /**< default border style */
    sio->bg = 0x000000;
    sio->fg = 0xc0c0c0;
    sio->border = 'r';
    sio->box_fg = 0xf00000;
    sio->box_bg = 0x000000;
    sio->ind_fg = 0xf00000;
    sio->ind_bg = 0x000000;
    sio->ran_fg = 0xf00000;
    sio->ran_bg = 0x000000;
    sio->title_fg = 0xf0f0f0;
    sio->title_bg = 0x000000;
    sio->nt_fg = 0xc0c0c0;
    sio->nt_bg = 0x000000;
    sio->nt_rev_fg = 0x000000;
    sio->nt_rev_bg = 0xc0c0c0;
    sio->nt_hl_fg = 0xf00000;
    sio->nt_hl_bg = 0x000000;
    sio->nt_hl_rev_fg = 0x000000;
    sio->nt_hl_rev_bg = 0xc0c0c0;
    sio->ln_fg = 0x0070ff;
    sio->ln_bg = 0x101010;
    sio->cmdln_fg = 0xd0d0d0;
    sio->cmdln_bg = 0x000000;
    init->f_erase_remainder = true;               /**< erase remainder on enter */
    init->brackets[0] = '\0';                     /**< field enclosure brackets */
    strnz__cpy(init->fill_char, " ", MAXLEN - 1); /**< field fill character */
    e = getenv("TERM");
    if (e == nullptr || *e == '\0')
        strnz__cpy(term, "xterm-256color", MAXLEN);
    else
        strnz__cpy(term, e, MAXLEN - 1);
    e = getenv("EDITOR");
    if (e && *e != '\0')
        strnz__cpy(init->editor, "vi", MAXLEN - 1);
    else
        strnz__cpy(init->editor, e, MAXLEN - 1);
    process_config_files(init);
    ui_log_ctx.min_level = init->log_min_level;
    ui_log_ctx.fd = ui_open_log();
    ui_log(INFO, "mapp_initialization");
    ui_log(INFO, _("config files processed"));
    init->mapp_spec[0] = '\0';
    init->argc = argc;
    argp_parse(&argp, argc, argv, 0, 0, init);
    strnz__cpy(sio->fill_char, init->fill_char, 1);
    strnz__cpy(sio->brackets, init->brackets, 2);
    if (f_write_config) {
        write_config(init);
        exit(EXIT_SUCCESS);
    }
}
/** @brief Parse command-line options and set Init struct values accordingly
    @ingroup init
    @param init - pointer to Init struct to be populated with option values
    @param argc - argument count from main()
    @param argv - argument vector from main()
    @returns 0 on success, -1 on failure
    @details This function uses the argp library to parse command-line
   options defined in the options array. It updates the Init struct with
   values from the options and handles any special flags for dumping or
   writing configuration.
 */
/*╭──────────────────────────────────────────────────────────────╮
  │ PARSE_OPT_ARGS                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
int parse_opt_args(Init *init, int argc, char **argv) {
    init->argc = destroy_argv(init->argc, init->argv);
    argp_parse(&argp, argc, argv, 0, 0, init);
    return 0;
}

/*╭──────────────────────────────────────────────────────────────╮
  │ ZERO_OPT_ARGS                                                │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Initialize optional arguments in the Init struct to default
   values
    @ingroup init
    @param init - pointer to Init struct to be initialized This function
   sets all optional argument fields in the Init struct to their default
   values before parsing command-line options or configuration file. This
   ensures that any fields not specified by the user will have known default
   values.
 */
void zero_opt_args(Init *init) {
    init->lines = 0;
    init->cols = 0;
    init->begx = 0;
    init->begy = 0;
    init->f_mapp_desc = false;
    init->f_provider_cmd = false;
    init->f_receiver_cmd = false;
    init->f_title = false;
    init->f_mapp_spec = false;
    init->f_help_spec = false;
    init->f_in_spec = false;
    init->f_out_spec = false;
    init->p_view_files = false;
    init->h_shift = 0;
    init->mapp_spec[0] = init->help_spec[0] = '\0';
    init->provider_cmd[0] = init->receiver_cmd[0] = '\0';
    init->title[0] = '\0';
    init->cmd[0] = init->cmd_all[0] = '\0';
    init->parent_cmd[0] = '\0';
    init->in_spec[0] = init->out_spec[0] = '\0';
    init->help_spec[0] = '\0';
    init->in_spec[0] = '\0';
    init->out_spec[0] = '\0';
}
/*╭──────────────────────────────────────────────────────────────╮
  │ PROCESS_CONFIG_FILES                                         │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief parse the configuration file specified in init->minitrc and set
   Init struct values accordingly
    @ingroup init
    @returns on success, -1 on failure
    @details Lines beginning with '#" are comments, discard.
    Copy line to tmp_str removing quotes, spaces, semicolons, and
   newlines.
    Record structure is "parse key=value pairs".
    Skip lines without '='.
    Set init struct values based on key.
    Skip unknown keys. */
int process_config_files(Init *init) {
    char config_file_name[MAXLEN];
    int rc;
    if (!init->minitrc[0]) {
        char *e = getenv("MINITRC");
        if (e)
            strnz__cpy(init->minitrc, e, MAXLEN - 1);
        else
            strnz__cpy(init->minitrc, "~/.minitrc", MAXLEN - 1);
    }

    expand_tilde(init->minitrc, MAXLEN - 1);
    strnz__cpy(config_file_name, init->minitrc, MAXLEN - 1);
    rc = process_config_file(config_file_name, init);

    expand_tilde(init->mapp_theme, MAXLEN - 1);
    strnz__cpy(config_file_name, init->mapp_theme, MAXLEN - 1);
    rc = process_config_file(config_file_name, init);
    return rc;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ PROCESS_CONFIG_FILE                                          │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief parse the configuration file specified in config_file_name and set
   Init struct values accordingly
    @ingroup init
    @param config_file_name - path to the configuration file to be parsed
    @param init - pointer to Init struct to be populated with option values
    @returns 0 on success, -1 on failure
    @details Lines beginning with '#" are comments, discard.
    Copy line to tmp_str removing quotes, spaces, semicolons, and
   newlines.
    Record structure is "parse key=value pairs".
    Skip lines without '='.
    Set init struct values based on key.
    Skip unknown keys. */
int process_config_file(char *config_file_name, Init *init) {
    char include_file_name[MAXLEN];
    char tmp_str[MAXLEN];
    char *src_p, *dp;
    SIO *sio = init->sio;
    char hex_clr_str[8];
    char key[MAXLEN];
    char value[MAXLEN];
    FILE *config_fp = fopen(config_file_name, "r");
    char quote_char = '\0';
    if (!config_fp) {
        fprintf(stderr, "failed to read file: %s %s\n", config_file_name, strerror(errno));
        return (-1);
    }
    while (fgets(tmp_str, sizeof(tmp_str), config_fp)) {
        bool inquotes = false;
        if (tmp_str[0] == '#')
            continue;
        src_p = tmp_str;
        key[0] = '\0';
        dp = key;
        // copy delimited by "=" into value
        while (*src_p != '\0') {
            if (*src_p == '\n')
                *dp = *src_p = '\0';
            if (*src_p == '=') {
                *dp = '\0';
                src_p++;
                break;
            }
            if (*src_p == '"' && *src_p == ' ') {
                src_p++;
                continue;
            }
            *dp++ = *src_p++;
        }
        value[0] = '\0';
        dp = value;
        // copy delimited by newline or unquoted "#" into value, removing quotes, spaces, semicolons, and newlines, but respecting quotes
        while (*src_p != '\0') {
            if ((*src_p == '"' || *src_p == '\'') && (*(src_p + 1) != '\\')) {
                if (!inquotes) {
                    inquotes = true;
                    quote_char = *src_p++;
                } else if (*src_p == quote_char) {
                    inquotes = false;
                    quote_char = '\0';
                }
            }
            if (!inquotes) {
                if (*src_p == '#') {
                    if (unstr_hex_clr(hex_clr_str, src_p)) {
                        strnz__cpy(value, hex_clr_str, MAXLEN - 1);
                        dp = value + strlen(value);
                    }
                    break;
                }
            }
            if (*src_p == ' ' || *src_p == ';') {
                src_p++;
                continue;
            }
            if (*src_p == '\n') {
                *src_p = '\0';
                break;
            }
            *dp++ = *src_p++;
        }
        *dp = '\0';
        if (key[0] == '\0')
            continue;
        if (value[0] == '\0')
            continue;
        if (!strcmp(key, "include")) {
            strnz__cpy(include_file_name, value, MAXLEN - 1);
            expand_tilde(include_file_name, MAXLEN - 1);
            process_config_file(include_file_name, init);
            continue;
        }
        if (!strcmp(key, "minitrc")) {
            strnz__cpy(init->minitrc, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "lines")) {
            init->lines = atoi(value);
            continue;
        }
        if (!strcmp(key, "cols")) {
            init->cols = atoi(value);
            continue;
        }
        if (!strcmp(key, "begy")) {
            init->begy = atoi(value);
            continue;
        }
        if (!strcmp(key, "begx")) {
            init->begx = atoi(value);
            continue;
        }
        if (!strcmp(key, "f_ln")) {
            init->f_ln = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_at_end_remove")) {
            init->f_at_end_remove = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_erase_remainder")) {
            init->f_erase_remainder = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "brackets")) {
            strnz__cpy(init->brackets, value, 2);
            continue;
        }
        if (!strcmp(key, "fill_char")) {
            if (strlen(value) > 1)
                value[1] = '\0';
            if (wcwidth((int)value[0]) > 1)
                value[0] = '?';
            strnz__cpy(init->fill_char, value, 4);
            continue;
        }
        if (!strcmp(key, "f_ignore_case")) {
            init->f_ignore_case = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "p_view_files")) {
            init->p_view_files = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_read_theme")) {
            init->f_read_theme = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_squeeze")) {
            init->f_squeeze = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_strip_ansi")) {
            init->f_strip_ansi = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "f_multiple_cmd_args")) {
            init->f_multiple_cmd_args = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "select_max")) {
            init->select_max = atoi(value);
            continue;
        }
        if (!strcmp(key, "tab_stop")) {
            init->tab_stop = atoi(value);
            continue;
        }
        if (!strcmp(key, "timeout_secs")) {
            init->timeout_secs = atoi(value);
            continue;
        }
        if (!strcmp(key, "h_shift")) {
            init->h_shift = atoi(value);
            continue;
        }
        if (!strcmp(key, "wrap")) {
            init->wrap = str_to_bool(value);
            continue;
        }
        if (!strcmp(key, "title")) {
            strnz__cpy(init->title, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "cmd")) {
            strnz__cpy(init->cmd, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "cmd_all")) {
            strnz__cpy(init->cmd_all, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "parent_cmd")) {
            strnz__cpy(init->parent_cmd, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "provider_cmd")) {
            strnz__cpy(init->provider_cmd, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "receiver_cmd")) {
            strnz__cpy(init->receiver_cmd, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "editor")) {
            strnz__cpy(init->editor, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "border")) {
            char c = value[0];
            if (c == 'r' || c == 'R')
                sio->border = 'r';
            else if (c == 's' || c == 'S')
                sio->border = 's';
            else if (c == 'd' || c == 'D')
                sio->border = 'd';
            else if (c == 'h' || c == 'H')
                sio->border = 'h';
            else
                sio->border = 'n';
            continue;
        }
        if (!strcmp(key, "fg")) {
            sscanf(value, "#%06x", &sio->fg);
            continue;
        }
        if (!strcmp(key, "bg")) {
            sscanf(value, "#%06x", &sio->bg);
            continue;
        }
        if (!strcmp(key, "box_fg")) {
            sscanf(value, "#%06x", &sio->fg);
            continue;
        }
        if (!strcmp(key, "box_bg")) {
            sscanf(value, "#%06x", &sio->box_bg);
            continue;
        }
        if (!strcmp(key, "ind_fg")) {
            sscanf(value, "#%06x", &sio->ind_fg);
            continue;
        }
        if (!strcmp(key, "ind_bg")) {
            sscanf(value, "#%06x", &sio->ind_bg);
            continue;
        }
        if (!strcmp(key, "brackets_fg")) {
            sscanf(value, "#%06x", &sio->brackets_fg);
            continue;
        }
        if (!strcmp(key, "brackets_bg")) {
            sscanf(value, "#%06x", &sio->brackets_bg);
            continue;
        }
        if (!strcmp(key, "fill_char_fg")) {
            sscanf(value, "#%06x", &sio->fill_char_fg);
            continue;
        }
        if (!strcmp(key, "fill_char_bg")) {
            sscanf(value, "#%06x", &sio->fill_char_bg);
            continue;
        }
        if (!strcmp(key, "ln_fg")) {
            sscanf(value, "#%06x", &sio->ln_fg);
            continue;
        }
        if (!strcmp(key, "ln_bg")) {
            sscanf(value, "#%06x", &sio->ln_bg);
            continue;
        }
        if (!strcmp(key, "cmdln_fg")) {
            sscanf(value, "#%06x", &sio->cmdln_fg);
            continue;
        }
        if (!strcmp(key, "cmdln_bg")) {
            sscanf(value, "#%06x", &sio->cmdln_bg);
            continue;
        }
        if (!strcmp(key, "nt_fg")) {
            sscanf(value, "#%06x", &sio->nt_fg);
            continue;
        }
        if (!strcmp(key, "nt_bg")) {
            sscanf(value, "#%06x", &sio->nt_bg);
            continue;
        }
        if (!strcmp(key, "nt_rev_fg")) {
            sscanf(value, "#%06x", &sio->nt_rev_fg);
            continue;
        }
        if (!strcmp(key, "nt_rev_bg")) {
            sscanf(value, "#%06x", &sio->nt_rev_bg);
            continue;
        }
        if (!strcmp(key, "nt_hl_fg")) {
            sscanf(value, "#%06x", &sio->nt_hl_fg);
            continue;
        }
        if (!strcmp(key, "nt_hl_bg")) {
            sscanf(value, "#%06x", &sio->nt_hl_bg);
            continue;
        }
        if (!strcmp(key, "nt_hl_rev_fg")) {
            sscanf(value, "#%06x", &sio->nt_hl_rev_fg);
            continue;
        }
        if (!strcmp(key, "nt_hl_rev_bg")) {
            sscanf(value, "#%06x", &sio->nt_hl_rev_bg);
            continue;
        }
        if (!strcmp(key, "title_fg")) {
            sscanf(value, "#%06x", &sio->title_fg);
            continue;
        }
        if (!strcmp(key, "title_bg")) {
            sscanf(value, "#%06x", &sio->title_bg);
            continue;
        }
        if (!strcmp(key, "ran_fg")) {
            sscanf(value, "#%06x", &sio->ran_fg);
            continue;
        }
        if (!strcmp(key, "ran_bg")) {
            sscanf(value, "#%06x", &sio->ran_bg);
            continue;
        }
        if (!strcmp(key, "red_gamma")) {
            sio->red_gamma = str_to_double(value);
            continue;
        }
        if (!strcmp(key, "green_gamma")) {
            sio->green_gamma = str_to_double(value);
            continue;
        }
        if (!strcmp(key, "blue_gamma")) {
            sio->blue_gamma = str_to_double(value);
            continue;
        }
        if (!strcmp(key, "gray_gamma")) {
            sio->gray_gamma = str_to_double(value);
            continue;
        }
        if (!strcmp(key, "black")) {
            sscanf(value, "#%06x", &sio->black);
            continue;
        }
        if (!strcmp(key, "red")) {
            sscanf(value, "#%06x", &sio->red);
            continue;
        }
        if (!strcmp(key, "green")) {
            sscanf(value, "#%06x", &sio->green);
            continue;
        }
        if (!strcmp(key, "yellow")) {
            sscanf(value, "#%06x", &sio->yellow);
            continue;
        }
        if (!strcmp(key, "blue")) {
            sscanf(value, "#%06x", &sio->blue);
            continue;
        }
        if (!strcmp(key, "magenta")) {
            sscanf(value, "#%06x", &sio->magenta);
            continue;
        }
        if (!strcmp(key, "cyan")) {
            sscanf(value, "#%06x", &sio->cyan);
            continue;
        }
        if (!strcmp(key, "white")) {
            sscanf(value, "#%06x", &sio->white);
            continue;
        }
        if (!strcmp(key, "orange")) {
            sscanf(value, "#%06x", &sio->orange);
            continue;
        }
        if (!strcmp(key, "bblack")) {
            sscanf(value, "#%06x", &sio->bblack);
            continue;
        }
        if (!strcmp(key, "bred")) {
            sscanf(value, "#%06x", &sio->bred);
            continue;
        }
        if (!strcmp(key, "bgreen")) {
            sscanf(value, "#%06x", &sio->bgreen);
            continue;
        }
        if (!strcmp(key, "byellow")) {
            sscanf(value, "#%06x", &sio->byellow);
            continue;
        }
        if (!strcmp(key, "bblue")) {
            sscanf(value, "#%06x", &sio->bblue);
            continue;
        }
        if (!strcmp(key, "bmagenta")) {
            sscanf(value, "#%06x", &sio->bmagenta);
            continue;
        }
        if (!strcmp(key, "bcyan")) {
            sscanf(value, "#%06x", &sio->bcyan);
            continue;
        }
        if (!strcmp(key, "bwhite")) {
            sscanf(value, "#%06x", &sio->bwhite);
            continue;
        }
        if (!strcmp(key, "borange")) {
            sscanf(value, "#%06x", &sio->borange);
            continue;
        }
        if (!strcmp(key, "mapp_spec")) {
            strnz__cpy(init->mapp_spec, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_data")) {
            strnz__cpy(init->mapp_data, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_help")) {
            strnz__cpy(init->mapp_help, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_home")) {
            strnz__cpy(init->mapp_home, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_msrc")) {
            strnz__cpy(init->mapp_msrc, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_user")) {
            strnz__cpy(init->mapp_user, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "mapp_theme")) {
            strnz__cpy(init->mapp_theme, value, MAXLEN - 1);
            continue;
        }
        if (!strcmp(key, "log_level")) {
            str_to_upper(value);
            if (!strcmp(value, "SILENT"))
                init->log_min_level = SILENT;
            else if (!strcmp(value, "DEBUG"))
                init->log_min_level = DEBUG;
            else if (!strcmp(value, "INFO"))
                init->log_min_level = INFO;
            else if (!strcmp(value, "WARN"))
                init->log_min_level = WARN;
            else if (!strcmp(value, "ERROR"))
                init->log_min_level = ERROR;
            else if (!strcmp(value, "FATAL"))
                init->log_min_level = FATAL;
            else
                init->log_min_level = SILENT;
            continue;
        }
    }
    (void)fclose(config_fp);
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ WRITE_CONFIG                                                 │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Write the current configuration to a file specified in
   init->minitrc
    @ingroup init
    @param init - pointer to Init struct containing current configuration
    @returns 0 on success, -1 on failure
    @details The configuration is written in key=value format, one per line.
    Lines beginning with '#' are comments and are ignored when reading
   the config file.
    The file is created if it does not exist, and overwritten if it
   does exist
 */
int write_config(Init *init) {
    char *e;
    char minitrc_dmp[MAXLEN];
    char tmp_str[MAXLEN];
    SIO *sio = init->sio;
    e = getenv("CMENU_HOME");
    minitrc_dmp[0] = '\0';
    char config_s[MAXLEN];
    if (e) {
        strnz__cpy(minitrc_dmp, e, MAXLEN - 1);
        strnz__cat(minitrc_dmp, "/", MAXLEN - 1);
    }
    strnz__cat(minitrc_dmp, "minitrc.dmp", MAXLEN - 1);
    ui_log(INFO, _("writing config file to: %s"), minitrc_dmp);
    FILE *minitrc_fp = fopen(minitrc_dmp, "w");
    if (minitrc_fp == (FILE *)0) {
        ssnprintf(em0, MAXLEN - 1, _("failed to open file: %s"), minitrc_dmp);
        ui_log(ERROR, "em0");
        return (-1);
    }
    (void)fprintf(minitrc_fp, "# %s\n", minitrc_dmp);
    char *doc_tbl[50] = {
        _("# C-Menu example configuration file"),
        "#",
        _("# This file is generated by C-Menu when run with the -W option."),
        _("# Copy this file and edit the copy because this file will be"),
        _("# overwritten each time C-Menu is run with the - W option."),
        "#",
        _("# C-Menu processes key value pairs in reading order from its"),
        _("# main configuraiton file, ~/ menuapp /.minitrc, and any other"),
        _("# configuration files sourced with include statements such as"),
        _("# the following:"),
        "#",
        _("# include = ~/menuapp/theme/default"),
        "#",
        _("# Assuming your configuration file is in ~/menuapp/theme/Red,"),
        _("# you could create a symbolic link named default that points to"),
        _("# Red, and then include default in your main configuration file."),
        _("# (Actually ~/menuapp/.minitrc already includes default, so you"),
        _("# would only need to create the theme file and the symbolic link."),
        "#",
        _("# ln -s Red default"),
        "#",
        _("# Key value pairs included from configuration files are"),
        _("# processed in reading order as they are included."),
        "#",
        _("# This is significant in the event that a key is included more"),
        _("# than once in the configuration file and / or included files."),
        _("# Only the last value read for a key will be used by C-Menu."),
        "#",
        _("# If you want to override key values in the C-Menu configuration"),
        _("# file, you can do so by inserting an include statement for a"),
        _("# supplemental configuration file below the keys you want to"),
        _("# override in the C-Menu configuration file. Conversely, if you"),
        _("# want to use a supplemental configuration as the default,"),
        _("# include it first."),
        "#",
        _("# Parsing: Lines beginning with # are comments and are ignored."),
        _("# Lines containing key=value pairs are parsed and the key and"),
        _("# value are extracted. Lines without an '=' are ignored. Values"),
        _("# are stripped of leading and trailing whitespace and quotes."),
        _("# Values can be enclosed in single or double quotes to preserve"),
        _("# leading and trailing whitespace. Values can also be specified"),
        _("# as hex color codes such as #ff0000 for red. If a value is"),
        _("# specified as a hex color code, it is parsed and stored as a"),
        _("# hex color code in the configuration. An unquoted '#' that is"),
        _("# not part of a six digit hex color code and after key values"),
        _("# have been extracted is the beginning of a comment."), ""};
    for (int i = 0; doc_tbl[i][0] != '\0'; i++)
        (void)fprintf(minitrc_fp, "%s\n", doc_tbl[i]);
    (void)fprintf(minitrc_fp, "#\n");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "parent_cmd", init->parent_cmd);
    print_argp_doc(minitrc_fp, config_s, "parent_cmd");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "cols", init->cols);
    print_argp_doc(minitrc_fp, config_s, "cols");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "lines", init->lines);
    print_argp_doc(minitrc_fp, config_s, "lines");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "title", init->title);
    print_argp_doc(minitrc_fp, config_s, "title");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "begx", init->begx);
    print_argp_doc(minitrc_fp, config_s, "begx");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "begy", init->begy);
    print_argp_doc(minitrc_fp, config_s, "begy");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "cmd_all", init->cmd_all);
    print_argp_doc(minitrc_fp, config_s, "cmd_all");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "cmd", init->cmd);
    print_argp_doc(minitrc_fp, config_s, "cmd");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_spec", init->mapp_spec);
    print_argp_doc(minitrc_fp, config_s, "mapp_spec");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "help_spec", init->help_spec);
    print_argp_doc(minitrc_fp, config_s, "help_spec");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "in_spec", init->in_spec);
    print_argp_doc(minitrc_fp, config_s, "in_spec");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "out_spec", init->out_spec);
    print_argp_doc(minitrc_fp, config_s, "out_spec");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "log_level", ui_log_ctx.level[init->log_min_level]);
    print_argp_doc(minitrc_fp, config_s, "log_level");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "receiver_cmd", init->receiver_cmd);
    print_argp_doc(minitrc_fp, config_s, "receiver_cmd");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "provider_cmd", init->provider_cmd);
    print_argp_doc(minitrc_fp, config_s, "provider_cmd");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_erase_remainder", init->f_erase_remainder ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_erase_remainder");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "fill_char", init->fill_char);
    print_argp_doc(minitrc_fp, config_s, "fill_char");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_strip_ansi", init->f_strip_ansi ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_strip_ansi");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_multiple_cmd_args", init->f_multiple_cmd_args ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_multiple_cmd_args");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "select_max", init->select_max);
    print_argp_doc(minitrc_fp, config_s, "select_max");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_ln", init->f_ln ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_ln");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_squeeze", init->f_squeeze ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_squeeze");
    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "tab_stop", init->tab_stop);
    print_argp_doc(minitrc_fp, config_s, "tab_stop");

    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "timeout_secs", init->timeout_secs);
    print_argp_doc(minitrc_fp, config_s, "timeout_secs");

    ssnprintf(config_s, MAXLEN - 1, "%s=%d", "h_shift", init->h_shift);
    print_argp_doc(minitrc_fp, config_s, "h_shift");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "brackets", init->brackets);
    print_argp_doc(minitrc_fp, config_s, "brackets");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "wrap", init->wrap ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "wrap");

    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_ignore_case", init->f_ignore_case ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_ignore_case");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "p_view_files", init->p_view_files ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "p_view_files");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "f_read_theme", init->f_read_theme ? "true" : "false");
    print_argp_doc(minitrc_fp, config_s, "f_read_theme");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "editor", init->editor);
    print_argp_doc(minitrc_fp, config_s, "editor");
    ssnprintf(config_s, MAXLEN - 1, "%s=%c", "border", sio->border);
    print_argp_doc(minitrc_fp, config_s, "border");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bg", sio->bg);
    print_argp_doc(minitrc_fp, config_s, "bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%6x", "fg", sio->fg);
    print_argp_doc(minitrc_fp, config_s, "fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "box_fg", sio->box_fg);
    print_argp_doc(minitrc_fp, config_s, "box_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "box_bg", sio->box_bg);
    print_argp_doc(minitrc_fp, config_s, "box_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ind_fg", sio->ind_fg);
    print_argp_doc(minitrc_fp, config_s, "ind_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ind_bg", sio->ind_bg);
    print_argp_doc(minitrc_fp, config_s, "ind_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "brackets_fg", sio->brackets_fg);
    print_argp_doc(minitrc_fp, config_s, "brackets_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "brackets_bg", sio->brackets_bg);
    print_argp_doc(minitrc_fp, config_s, "brackets_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "fill_char_fg", sio->fill_char_fg);
    print_argp_doc(minitrc_fp, config_s, "fill_char_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "fill_char_bg", sio->fill_char_bg);
    print_argp_doc(minitrc_fp, config_s, "fill_char_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ln_bg", sio->ln_bg);
    print_argp_doc(minitrc_fp, config_s, "ln_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ln_fg", sio->ln_fg);
    print_argp_doc(minitrc_fp, config_s, "ln_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "cmdln_bg", sio->cmdln_bg);
    print_argp_doc(minitrc_fp, config_s, "cmdln_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "cmdln_fg", sio->cmdln_fg);
    print_argp_doc(minitrc_fp, config_s, "cmdln_fg");

    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_fg", sio->nt_fg);
    print_argp_doc(minitrc_fp, config_s, "nt_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_bg", sio->nt_bg);
    print_argp_doc(minitrc_fp, config_s, "nt_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_hl_fg", sio->nt_hl_fg);
    print_argp_doc(minitrc_fp, config_s, "nt_hl_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_hl_bg", sio->nt_hl_bg);
    print_argp_doc(minitrc_fp, config_s, "nt_hl_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_rev_fg", sio->nt_rev_fg);
    print_argp_doc(minitrc_fp, config_s, "nt_rev_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_rev_bg", sio->nt_rev_bg);
    print_argp_doc(minitrc_fp, config_s, "nt_rev_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_hl_rev_fg", sio->nt_hl_rev_fg);
    print_argp_doc(minitrc_fp, config_s, "nt_hl_rev_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "nt_hl_rev_bg", sio->nt_hl_rev_bg);
    print_argp_doc(minitrc_fp, config_s, "nt_hl_rev_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "title_fg", sio->title_fg);
    print_argp_doc(minitrc_fp, config_s, "title_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "title_bg", sio->title_bg);
    print_argp_doc(minitrc_fp, config_s, "title_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ran_fg", sio->ran_fg);
    print_argp_doc(minitrc_fp, config_s, "ran_fg");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "ran_bg", sio->ran_bg);
    print_argp_doc(minitrc_fp, config_s, "ran_bg");
    ssnprintf(config_s, MAXLEN - 1, "%s=%0.2f", "blue_gamma", sio->blue_gamma);
    print_argp_doc(minitrc_fp, config_s, "blue_gamma");
    ssnprintf(config_s, MAXLEN - 1, "%s=%0.2f", "gray_gamma", sio->gray_gamma);
    print_argp_doc(minitrc_fp, config_s, "gray_gamma");
    ssnprintf(config_s, MAXLEN - 1, "%s=%0.2f", "green_gamma", sio->green_gamma);
    print_argp_doc(minitrc_fp, config_s, "green_gamma");
    ssnprintf(config_s, MAXLEN - 1, "%s=%0.2f", "red_gamma", sio->red_gamma);
    print_argp_doc(minitrc_fp, config_s, "red_gamma");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "black", sio->black);
    print_argp_doc(minitrc_fp, config_s, "black");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "red", sio->red);
    print_argp_doc(minitrc_fp, config_s, "red");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "green", sio->green);
    print_argp_doc(minitrc_fp, config_s, "green");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "yellow", sio->yellow);
    print_argp_doc(minitrc_fp, config_s, "yellow");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "blue", sio->blue);
    print_argp_doc(minitrc_fp, config_s, "blue");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "magenta", sio->magenta);
    print_argp_doc(minitrc_fp, config_s, "magenta");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "cyan", sio->cyan);
    print_argp_doc(minitrc_fp, config_s, "cyan");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "white", sio->white);
    print_argp_doc(minitrc_fp, config_s, "white");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bblack", sio->bblack);
    print_argp_doc(minitrc_fp, config_s, "bblack");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bred", sio->bred);
    print_argp_doc(minitrc_fp, config_s, "bred");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bgreen", sio->bgreen);
    print_argp_doc(minitrc_fp, config_s, "bgreen");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "byellow", sio->byellow);
    print_argp_doc(minitrc_fp, config_s, "byellow");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bblue", sio->bblue);
    print_argp_doc(minitrc_fp, config_s, "bblue");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bmagenta", sio->bmagenta);
    print_argp_doc(minitrc_fp, config_s, "bmagenta");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bcyan", sio->bcyan);
    print_argp_doc(minitrc_fp, config_s, "bcyan");
    ssnprintf(config_s, MAXLEN - 1, "%s=#%06x", "bwhite", sio->bwhite);
    print_argp_doc(minitrc_fp, config_s, "bwhite");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_data", init->mapp_data);
    print_argp_doc(minitrc_fp, config_s, "mapp_data");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_help", init->mapp_help);
    print_argp_doc(minitrc_fp, config_s, "mapp_help");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_home", init->mapp_home);
    print_argp_doc(minitrc_fp, config_s, "mapp_home");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_msrc", init->mapp_msrc);
    print_argp_doc(minitrc_fp, config_s, "mapp_msrc");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_user", init->mapp_user);
    print_argp_doc(minitrc_fp, config_s, "mapp_user");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "mapp_theme", init->mapp_theme);
    print_argp_doc(minitrc_fp, config_s, "mapp_theme");
    ssnprintf(config_s, MAXLEN - 1, "%s=%s", "include", init->mapp_theme);
    (void)fprintf(minitrc_fp, "%-34s # default theme file\n", config_s);
    strnz__cpy(tmp_str, "Configuration written to file: ", MAXLEN - 1);
    strnz__cat(tmp_str, minitrc_dmp, MAXLEN - 1);
    ui_perror(tmp_str);
    return 0;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ PRINT_ARGP_DOC                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
void print_argp_doc(FILE *minitrc_fp, char *config_s, char *key) {
    char comment[MAXLEN];
    comment[0] = '\0';
    if (get_argp_doc_by_name(comment, options, key))
        (void)fprintf(minitrc_fp, "%-34s # %s\n", config_s, comment);
    else
        (void)fprintf(minitrc_fp, "%-34s #\n", config_s);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ DERIVE_FILE_SPEC                                             │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Derive full file specification from directory and file name
    @ingroup init
    @param file_spec - output full file specification
    @param dir - directory path
    @param file_name - file name
    @returns true if file_spec is derived, false otherwise
    @details If dir is nullptr, use MAPP_DIR environment variable or default
   directory, ~/menuapp.
    file_spec should be a pre-allocated char array of size MAXLEN to
   hold the resulting file specification
 */
bool derive_file_spec(char *file_spec, char *dir, char *file_name) {
    char tmp_str[MAXLEN];
    char ts2[MAXLEN];
    char *e;

    if (!file_name || !*file_name) {
        *file_spec = '\0';
        return false;
    }
    if (dir) {
        strnz__cpy(tmp_str, dir, MAXLEN - 1);
    } else {
        e = getenv("MAPP_DIR");
        if (e) {
            strnz__cpy(tmp_str, e, MAXLEN - 1);
        } else {
            strnz__cpy(tmp_str, "~/menuapp", MAXLEN - 1);
        }
    }
    trim_path(tmp_str);
    strnz__cpy(ts2, tmp_str, MAXLEN - 1);
    // construct the full file specification
    // check that the file exists and is readable
    strnz__cpy(file_spec, ts2, MAXLEN - 1);
    strnz__cat(file_spec, "/", MAXLEN - 1);
    strnz__cat(file_spec, file_name, MAXLEN - 1);
    return true;
}
/*╭──────────────────────────────────────────────────────────────╮
  │ DISPLAY_VERSION                                              │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Display the version information of the application
    @ingroup init
    @details The version information is defined in the mapp_version variable
   and is printed to stdout when this function is called. */
void display_version() {
    fprintf(stdout, "\nC-Menu %s\n", CM_VERSION);
    fprintf(stdout, "\nC-Menu %s\n", CM_VERSION);
    fprintf(stdout, "C version: %ld\n", __STDC_VERSION__);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ OPT_PRT_CHAR                                                 │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Print an option and its value in a formatted manner
    @ingroup init
    @param o - option flag (e.g., "-a:")
    @param name - option name (e.g., "--minitrc")
    @param value - option value to print
    @details This function is used to display the current configuration options
   and their values in a readable format. */
void opt_prt_char(const char *o, const char *name, const char *value) {
    fprintf(stdout, "%3s %-15s: %s\n", o, name, value);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ OPT_PRT_STR                                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Print an option and its value in a formatted manner for integer
   values
    @ingroup init
    @param o - option flag (e.g., "-C:")
    @param name - option name (e.g., "--cols")
    @param value - integer option value to print
    @details This function is used to display the current configuration options
   and their integer values in a readable format. */
void opt_prt_str(const char *o, const char *name, const char *value) {
    fprintf(stdout, "%3s %-15s: %s\n", o, name, value);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ OPT_PRT_INT                                                  │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Print an option and its value in a formatted manner for integer
   values
    @ingroup init
    @param o - option flag (e.g., "-C:")
    @param name - option name (e.g., "--cols")
    @param value - integer option value to print
    @details This function is used to display the current configuration options
   and their integer values in a readable format. */
void opt_prt_int(const char *o, const char *name, int value) {
    fprintf(stdout, "%3s %-15s: %d\n", o, name, value);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ OPT_PRT_DOUBLE                                               │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Print an option and its value in a formatted manner for double
   values
    @ingroup init
    @param o - option flag (e.g., "-r:")
    @param name - option name (e.g., "red_gamma")
    @param value - double option value to print
    @details This function is used to display the current configuration options
   and their double values in a readable format. */
void opt_prt_double(const char *o, const char *name, double value) {
    fprintf(stdout, "%3s %-15s: %0.2f\n", o, name, value);
}
/*╭──────────────────────────────────────────────────────────────╮
  │ OPT_PRT_BOOL                                                 │
  ╰──────────────────────────────────────────────────────────────╯*/
/** @brief Print an option and its value in a formatted manner for boolean
   values
    @ingroup init
    @param o - option flag (e.g., "-z")
    @param name - option name (e.g., "f_squeeze")
    @param value - boolean option value to print
    @details This function is used to display the current configuration options
   and their boolean values in a readable format, printing "true" or "false"
   based on the value. */
void opt_prt_bool(const char *o, const char *name, bool value) {
    fprintf(stdout, "%3s %-15s: %s\n", o, name, value ? "true" : "false");
}
