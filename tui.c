#include "tui.h"

static struct termios orig_termios;

/* ── Terminal setup ──────────────────────────────────────────── */

void tui_init(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN]  = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    printf(HIDE_CURSOR);
    fflush(stdout);
}

void tui_cleanup(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    printf(SHOW_CURSOR RESET);
    fflush(stdout);
}

int tui_getch(void) {
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) < 0) return -1;
    return (int)c;
}

/* Returns KEY_UP or KEY_DOWN if arrow, else returns the char */
int tui_read_arrow(void) {
    int c = tui_getch();
    if (c == KEY_ESC) {
        unsigned char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) < 0) return KEY_ESC;
        if (read(STDIN_FILENO, &seq[1], 1) < 0) return KEY_ESC;
        if (seq[0] == '[') return (int)seq[1]; /* 'A' up, 'B' down */
    }
    return c;
}

void tui_clear(void) {
    printf(CLEAR_SCREEN);
    fflush(stdout);
}

/* ── Helpers ─────────────────────────────────────────────────── */

static void repeat_str(const char *s, int n) {
    for (int i = 0; i < n; i++) printf("%s", s);
}

/* ── Border drawing ──────────────────────────────────────────── */

void tui_draw_border(int row, int col, int height, int width) {
    printf(CLR_BORDER);
    CURSOR_POS(row, col);
    printf(BOX_TL); repeat_str(BOX_H, width - 2); printf(BOX_TR);
    for (int r = 1; r < height - 1; r++) {
        CURSOR_POS(row + r, col);
        printf(BOX_V);
        CURSOR_POS(row + r, col + width - 1);
        printf(BOX_V);
    }
    CURSOR_POS(row + height - 1, col);
    printf(BOX_BL); repeat_str(BOX_H, width - 2); printf(BOX_BR);
    printf(RESET);
    fflush(stdout);
}

void tui_draw_hline(int row, int col, int width) {
    printf(CLR_BORDER);
    CURSOR_POS(row, col);
    printf(BOX_ML); repeat_str(BOX_H, width - 2); printf(BOX_MR);
    printf(RESET);
    fflush(stdout);
}

/* ── Header ──────────────────────────────────────────────────── */

void tui_header(const char *title) {
    int w = 60;
    tui_draw_border(1, 1, 3, w);
    int tlen = (int)strlen(title);
    int col  = (w - tlen) / 2 + 1;
    CURSOR_POS(2, col);
    printf(CLR_TITLE "%s" RESET, title);
    fflush(stdout);
}

/* ── Status bar ──────────────────────────────────────────────── */

void tui_statusbar(const char *hint) {
    CURSOR_POS(24, 1);
    printf(CLR_DIM "%-78s" RESET, hint);
    fflush(stdout);
}

/* ── Messages ────────────────────────────────────────────────── */

void tui_msg_success(const char *msg) {
    CURSOR_POS(22, 3);
    printf(CLR_SUCCESS "✔  %s" RESET "                              ", msg);
    fflush(stdout);
}

void tui_msg_error(const char *msg) {
    CURSOR_POS(22, 3);
    printf(CLR_ERROR "✘  %s" RESET "                              ", msg);
    fflush(stdout);
}

void tui_msg_warn(const char *msg) {
    CURSOR_POS(22, 3);
    printf(CLR_WARN "⚠  %s" RESET "                              ", msg);
    fflush(stdout);
}

void tui_pause(const char *msg) {
    CURSOR_POS(22, 3);
    printf(CLR_DIM "%s" RESET, msg ? msg : "Press any key to continue...");
    fflush(stdout);
    tui_getch();
}

/* ── Splash screen ───────────────────────────────────────────── */

void tui_splash(void) {
    tui_clear();

    /* ASCII art — centered vertically starting row 3 */
    const char *art[] = {
        " ██╗     ██╗██████╗ ██████╗  █████╗ ██████╗ ██╗   ██╗",
        " ██║     ██║██╔══██╗██╔══██╗██╔══██╗██╔══██╗╚██╗ ██╔╝",
        " ██║     ██║██████╔╝██████╔╝███████║██████╔╝ ╚████╔╝ ",
        " ██║     ██║██╔══██╗██╔══██╗██╔══██║██╔══██╗  ╚██╔╝  ",
        " ███████╗██║██████╔╝██║  ██║██║  ██║██║  ██║   ██║   ",
        " ╚══════╝╚═╝╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝  ",
    };

    int art_rows = (int)(sizeof(art) / sizeof(art[0]));
    for (int i = 0; i < art_rows; i++) {
        CURSOR_POS(3 + i, 2);
        printf(CLR_TITLE "%s" RESET, art[i]);
    }

    CURSOR_POS(10, 16);
    printf(BOLD FG_WHITE "S T U D E N T   L I B R A R Y   S Y S T E M" RESET);

    /* Divider */
    CURSOR_POS(12, 2);
    printf(CLR_BORDER);
    repeat_str(BOX_H, 58);
    printf(RESET);

    /* Credits box */
    CURSOR_POS(14, 14); printf(CLR_DIM "Developed by   " RESET CLR_HEADER ": Ryan Cyriac" RESET);
    CURSOR_POS(15, 14); printf(CLR_DIM "Institution    " RESET CLR_HEADER ": GPC Pala" RESET);
    CURSOR_POS(16, 14); printf(CLR_DIM "Course         " RESET CLR_HEADER ": Computer Engineering — S4" RESET);
    CURSOR_POS(17, 14); printf(CLR_DIM "Version        " RESET CLR_HEADER ": 1.0" RESET);
    CURSOR_POS(18, 14); printf(CLR_DIM "Built with     " RESET CLR_HEADER ": C99 · ANSI TUI · File I/O" RESET);

    /* Divider */
    CURSOR_POS(20, 2);
    printf(CLR_BORDER);
    repeat_str(BOX_H, 58);
    printf(RESET);

    CURSOR_POS(21, 18);
    printf(CLR_DIM "[ Press any key to enter ]" RESET);

    fflush(stdout);
    tui_getch();
}

/* ── Arrow-key menu ──────────────────────────────────────────── */

int tui_menu(const char *title, const char **items, int count) {
    int sel = 0;
    int box_w  = 50;
    int box_row = 4;
    int box_col = 5;

    while (1) {
        tui_clear();
        tui_header("  STUDENT LIBRARY SYSTEM  v1.0  ");
        tui_draw_border(box_row, box_col, count + 4, box_w);

        /* Submenu title */
        tui_draw_hline(box_row + 2, box_col, box_w);
        CURSOR_POS(box_row + 1, box_col + (box_w - (int)strlen(title)) / 2);
        printf(CLR_HEADER "%s" RESET, title);

        for (int i = 0; i < count; i++) {
            CURSOR_POS(box_row + 3 + i, box_col + 2);
            if (i == sel) {
                printf(CLR_SELECT "  ▶  %-40s" RESET, items[i]);
            } else {
                printf("     " FG_WHITE "%-40s" RESET, items[i]);
            }
        }

        tui_statusbar(" ↑↓ Navigate    Enter Select    q Quit");
        fflush(stdout);

        int key = tui_read_arrow();
        if (key == KEY_UP)    { sel = (sel - 1 + count) % count; }
        else if (key == KEY_DOWN)  { sel = (sel + 1) % count; }
        else if (key == KEY_ENTER || key == '\r') { return sel; }
        else if (key == KEY_QUIT || key == KEY_ESC) { return -1; }
    }
}

/* ── Input helpers ───────────────────────────────────────────── */

void tui_input(const char *prompt, char *buf, int maxlen) {
    /* Temporarily restore canonical mode for text input */
    struct termios cooked = orig_termios;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &cooked);
    printf(SHOW_CURSOR);

    printf(CLR_PROMPT "  ➤  %s: " RESET, prompt);
    fflush(stdout);
    if (fgets(buf, maxlen, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    }

    /* Go back to raw */
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN]  = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    printf(HIDE_CURSOR);
}

int tui_input_int(const char *prompt) {
    char buf[32];
    tui_input(prompt, buf, sizeof(buf));
    return atoi(buf);
}

int tui_confirm(const char *msg) {
    CURSOR_POS(21, 3);
    printf(CLR_WARN "⚠  %s  " CLR_KEY "[y/n]" RESET ": ", msg);
    fflush(stdout);

    /* Restore for single char read */
    printf(SHOW_CURSOR);
    struct termios cooked = orig_termios;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &cooked);
    int c = getchar();
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN]  = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    printf(HIDE_CURSOR);
    return (c == 'y' || c == 'Y');
}

/* ── Table display ───────────────────────────────────────────── */

void tui_table_header(const char *cols[], const int widths[], int ncols) {
    printf(CLR_HEADER "  ");
    for (int i = 0; i < ncols; i++) {
        printf("%-*s  ", widths[i], cols[i]);
    }
    printf(RESET "\n");
    printf(CLR_BORDER "  ");
    for (int i = 0; i < ncols; i++) {
        for (int j = 0; j < widths[i]; j++) printf("─");
        printf("  ");
    }
    printf(RESET "\n");
}

void tui_table_row(const char *vals[], const int widths[], int ncols, int highlight) {
    printf(highlight ? CLR_SELECT : FG_WHITE);
    printf("  ");
    for (int i = 0; i < ncols; i++) {
        printf("%-*s  ", widths[i], vals[i] ? vals[i] : "");
    }
    printf(RESET "\n");
}
