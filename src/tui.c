/// @file tui.c
/// @author Callum Smith, Alexander Wallace
/// Terminal UI components for Goblin Net

#include "tui.h"

// Colours
#define ANSI_BLACK      "\033[30m"
#define ANSI_RED        "\033[31m"
#define ANSI_GREEN      "\033[32m"
#define ANSI_YELLOW     "\033[33m"
#define ANSI_BLUE       "\033[34m"
#define ANSI_MAGENTA    "\033[35m"
#define ANSI_CYAN       "\033[36m"
#define ANSI_WHITE      "\033[37m"
#define ANSI_RESET      "\033[0m"
#define ANSI_BOLD       "\033[1m"


static struct winsize win;
static struct termios original;

struct winsize* display_init()
{
    struct termios settings;

    if (tcgetattr(STDIN_FILENO, &original) == -1)
        return NULL;

    settings = original;

    settings.c_lflag &= ~(ECHO | ICANON);

    settings.c_cc[VMIN] = 1;
    settings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &settings) == -1)
        return NULL;

    printf("\033[2J");    // Clear screen
    printf("\033[H");     // Cursor to home (0,0)
    printf("\033[?25l");  // Hide cursor
    printf("\033[?1049h"); // funky buiffer

    fflush(stdout);

    // Query for the window size
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);

    main_menu(&win);

    return &win;
}

void display_cleanup()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);

    printf("\033[0m");    // Resets the colours
    printf("\033[?25h");  // Shows cursor
    printf("\033[?1049l");

    fflush(stdout);
}

static void main_menu(struct winsize* win)
{
    top_banner(win);

    printf("\n");

    commands(win);

    fflush(stdout);
}

static void commands(struct winsize* win)
{
    (void) win;

    printf("\033[%d;%dH", 8, 6);
    printf(ANSI_BOLD "H" ANSI_RESET "ost.");
    printf("\033[%d;%dH", 10, 6);
    printf(ANSI_BOLD "J" ANSI_RESET "oin.");
    printf("\033[%d;%dH", 12, 6);
    printf(ANSI_BOLD "V" ANSI_RESET "oice.");
    printf("\033[%d;%dH", 14, 6);
    printf(ANSI_BOLD "Q" ANSI_RESET "uit.");

}

static void top_banner(struct winsize* win)
{
    // 45 Chars Accross, default terminal is 80 half is 23
    const char *banner[] = {
        "   ____       _     _ _       _   _      _   ",
        "  / ___| ___ | |__ | (_)_ __ | \\ | | ___| |_ ",
        " | |  _ / _ \\| '_ \\| | | '_ \\|  \\| |/ _ \\ __|",
        " | |_| | (_) | |_) | | | | | | |\\  |  __/ |_ ",
        "  \\____|\\___/|_.__/|_|_|_| |_|_| \\_|\\___|\\__|"
    };


    int start = (win->ws_col / 2) - 23;
    printf(ANSI_GREEN);

    for (int i = 0; i < 5; i++) {
        printf("\033[%d;%dH", i+1, start);
        printf("%s", banner[i]);
    }
    printf(ANSI_RESET "\n");

    fflush(stdout);
}