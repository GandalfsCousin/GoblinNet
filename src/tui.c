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

char* colours[] = {ANSI_BLACK, ANSI_RED, ANSI_GREEN, ANSI_YELLOW, ANSI_BLUE, ANSI_MAGENTA, ANSI_CYAN};
pallet COLOUR_BANNER = {.colours = colours, .nColours = 7, .curColour = ANSI_GREEN, .curColourI = 2};

static struct winsize win;
static struct termios original;

// Globals for colours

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
            cell* frontCell = &front->matrix[i][j];
            cell* backCell = &back->matrix[i][j];
            if (!cellcmp(frontCell, backCell)) {
                // moves to location
                printf("\033[%d;%dH", i + 1, j + 1);
                // prints commands
                if (!cmdscmp()) {
                    format(backCell);
                }
                // prints char
                printf("%c", backCell->c);
                frontCell->c = backCell->c;
                frontCell->fg = backCell->fg;
                frontCell->bg = backCell->bg;
                frontCell->bold = backCell->bold;
                frontCell->italic = backCell->italic;
                frontCell->underline = backCell->underline;
            }
        }
    }

    fflush(stdout);
    back->changed = false;

}

bool cellcmp(cell* c1, cell* c2)
{
    if (c1->c != c2->c ||
        c1->bold != c2->bold ||
        c1->italic != c2->italic ||
        c1->underline != c2->underline)
    {
        return false;
    }

    if (strcmp(c1->fg, c2->fg) != 0 || strcmp(c1->bg, c2->bg) != 0) {
        return false;
    }

    return true;
}

bool cmdscmp()
{
    return false;
}

cell default_cell()
{
    cell tmp = {.c = ' ', .fg = "\033[39m", .bg = "\033[49m", .bold = false, .italic = false, .underline = false};
    return tmp;
}

void format(cell* c)
{
    printf("%s", c->fg);
    printf("%s", c->bg);

    if (c->bold) {
        printf("\033[1m");
    }
    if (c->italic) {
        printf("\033[3m");
    }
    if (c->underline) {
        printf("\033[4m");
    }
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
        for (size_t j = 0; j < strlen(banner[i]); j++) {
            cell* cellPtr = &frame->matrix[i + 1][start + j];
            cellPtr->c = banner[i][j];
            cellPtr->fg = COLOUR_BANNER.curColour;
        }
    }

    frame->changed = true;
}

void change_colour_top_banner(frame* frame)
{
    COLOUR_BANNER.curColourI = (COLOUR_BANNER.curColourI + 1) % COLOUR_BANNER.nColours;
    COLOUR_BANNER.curColour = COLOUR_BANNER.colours[COLOUR_BANNER.curColourI];
    load_top_banner(frame);
}


void load_commands(frame* frame)
{
    const char *cmds[] = {
        "-#- Host",
        "-#- Join",
        "-#- Voice",
        "-#- Quit",
    };

    for (int i = 0; i < 4; i++) {
        for (size_t j = 0; j < strlen(cmds[i]); j++) {
            frame->matrix[2*i + 10][9 + j].c = cmds[i][j];
        }
    }
}