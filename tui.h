#ifndef TUI_H
#define TUI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

/* ── ANSI Colors ─────────────────────────────────────────────── */
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"

#define FG_BLACK    "\033[30m"
#define FG_RED      "\033[31m"
#define FG_GREEN    "\033[32m"
#define FG_YELLOW   "\033[33m"
#define FG_BLUE     "\033[34m"
#define FG_MAGENTA  "\033[35m"
#define FG_CYAN     "\033[36m"
#define FG_WHITE    "\033[37m"

#define BG_BLACK    "\033[40m"
#define BG_BLUE     "\033[44m"
#define BG_CYAN     "\033[46m"
#define BG_WHITE    "\033[47m"

/* Semantic colors */
#define CLR_TITLE   BOLD FG_CYAN
#define CLR_HEADER  BOLD FG_WHITE
#define CLR_SELECT  BOLD BG_BLUE FG_WHITE
#define CLR_SUCCESS BOLD FG_GREEN
#define CLR_ERROR   BOLD FG_RED
#define CLR_WARN    BOLD FG_YELLOW
#define CLR_DIM     DIM FG_WHITE
#define CLR_PROMPT  BOLD FG_YELLOW
#define CLR_BORDER  FG_CYAN
#define CLR_KEY     BOLD FG_CYAN

/* ── Terminal control ────────────────────────────────────────── */
#define CLEAR_SCREEN    "\033[2J\033[H"
#define HIDE_CURSOR     "\033[?25l"
#define SHOW_CURSOR     "\033[?25h"
#define CURSOR_POS(r,c) printf("\033[%d;%dH", (r), (c))

/* Key codes */
#define KEY_UP    'A'
#define KEY_DOWN  'B'
#define KEY_ENTER '\n'
#define KEY_ESC   27
#define KEY_QUIT  'q'

/* ── Box drawing chars ───────────────────────────────────────── */
#define BOX_TL  "╔"
#define BOX_TR  "╗"
#define BOX_BL  "╚"
#define BOX_BR  "╝"
#define BOX_H   "═"
#define BOX_V   "║"
#define BOX_ML  "╠"
#define BOX_MR  "╣"
#define BOX_TM  "╦"
#define BOX_BM  "╩"

/* ── TUI Functions ───────────────────────────────────────────── */
void tui_init(void);
void tui_cleanup(void);
int  tui_getch(void);
int  tui_read_arrow(void);
void tui_clear(void);

void tui_splash(void);
void tui_draw_border(int row, int col, int height, int width);
void tui_draw_hline(int row, int col, int width);
void tui_statusbar(const char *hint);
void tui_header(const char *title);

void tui_msg_success(const char *msg);
void tui_msg_error(const char *msg);
void tui_msg_warn(const char *msg);

int  tui_menu(const char *title, const char **items, int count);
void tui_input(const char *prompt, char *buf, int maxlen);
int  tui_input_int(const char *prompt);
int  tui_confirm(const char *msg);

void tui_table_header(const char *cols[], const int widths[], int ncols);
void tui_table_row(const char *vals[], const int widths[], int ncols, int highlight);

void tui_pause(const char *msg);

#endif
