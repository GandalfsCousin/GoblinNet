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
    printf("\033[?1049h"); // funky buffer

    fflush(stdout);

    // Query for the window size
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);


    return &win;
}

void display_cleanup()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);

    printf("\033[0m");    // Resets the colours
    printf("\033[?25h");  // Shows cursor
    printf("\033[?1049l"); // Canonical

    fflush(stdout);
}



// Updates the terminal UI to the back if there is a change, updating the front if so
void update_display(frame* front, frame* back)
{
    // Check dif between back and front
    if (!back->changed) {
        // Early return on no change recorded
        return;
    }
    // safely assume they are same size
    for (int i = 0; i < back->height; i++) {
        for (int j = 0; j < back->width; j++) {
            if (back->matrix[i][j] != front->matrix[i][j]) {
                printf("\033[%d;%dH", i + 1, j + 1); // moves to location
                printf("%c", back->matrix[i][j]);
                front->matrix[i][j] = back->matrix[i][j];
            }
        }
    }

    fflush(stdout);
    back->changed = false;

}

// Load the top banner into the frame
void load_top_banner(frame* frame)
{
    // 5x45
    int w = 45;
    const char *banner[] = {
        "   ____       _     _ _       _   _      _   ",
        "  / ___| ___ | |__ | (_)_ __ | \\ | | ___| |_ ",
        " | |  _ / _ \\| '_ \\| | | '_ \\|  \\| |/ _ \\ __|",
        " | |_| | (_) | |_) | | | | | | |\\  |  __/ |_    ",
        "  \\____|\\___/|_.__/|_|_|_| |_|_| \\_|\\___|\\__|"
    };

    // want to centre it 
    int start = (frame->width - w) / 2;

    if (frame->width < w || frame->height < 6) {
        return;
    }

    for (int i = 0; i < 5; i++) {
        memcpy(&frame->matrix[i + 1][start], banner[i], strlen(banner[i]));
    }

    frame->changed = true;
}

void load_commands(frame* frame)
{
    const char *cmds[] = {
        "Host",
        "Join",
        "Voice",
        "Quit",
    };

    for (int i = 0; i < 4; i++) {
        memcpy(&frame->matrix[2*i + 10][6], cmds[i], strlen(cmds[i]));
    }

}