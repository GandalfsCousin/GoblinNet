/// @file tui.c
/// @author Callum Smith, Alexander Wallace
/// Terminal UI components for Goblin Net

#include "tui.h"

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

    cell lastCell = {
        .fg = NULL,
        .bg = NULL,
        .bold = false,
        .italic = false,
        .underline = false
    };

    // safely assume they are same size
    for (int i = 0; i < back->height; i++) {
        for (int j = 0; j < back->width; j++) {
            cell* frontCell = &front->matrix[i][j];
            cell* backCell = &back->matrix[i][j];
            if (!cellcmp(frontCell, backCell)) {
                // moves to location
                printf("\033[%d;%dH", i + 1, j + 1);
                // prints commands
                if (!cmdscmp(&lastCell, backCell)) {
                    format(backCell);
                    lastCell = *backCell;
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


void resize_frame(frame* frame, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // Allocate new matrix
    cell** newMatrix = malloc(height * sizeof(cell*));

    if (newMatrix == NULL) {
        perror("malloc");
        return;
    }

    // Allocate each row
    for (int i = 0; i < height; i++) {
        newMatrix[i] = malloc(width * sizeof(cell));

        if (newMatrix[i] == NULL) {
            perror("malloc");

            // Free partially allocated matrix
            for (int j = 0; j < i; j++) {
                free(newMatrix[j]);
            }

            free(newMatrix);
            return;
        }

        for (int j = 0; j < width; j++) {
            newMatrix[i][j] = default_cell();
        }
    }

    // Free old matrix
    for (int i = 0; i < frame->height; i++) {
        free(frame->matrix[i]);
    }

    free(frame->matrix);

    // Assign new matrix and dimensions
    frame->matrix = newMatrix;
    frame->width = width;
    frame->height = height;
    frame->changed = true;
}


bool cellcmp(cell* c1, cell* c2)
{
    if (c1->c != c2->c) {
        return false;
    }

    return cmdscmp(c1, c2);
}


bool cmdscmp(cell* c1, cell* c2)
{
    if (!c1->fg || !c1->bg || !c2->fg || !c2->bg){
        return false;
    }

    if (c1->bold != c2->bold ||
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


cell default_cell()
{
    cell tmp = {
        .c = ' ', 
        .fg = THEMES.curTheme.text, 
        .bg = THEMES.curTheme.background, 
        .bold = false, 
        .italic = false, 
        .underline = false
    };
    return tmp;
}


void format(cell* c)
{
    printf("%s", c->fg);
    printf("%s", c->bg);

    printf(c->bold ? "\033[1m" : "\033[22m");
    printf(c->italic ? "\033[3m" : "\033[23m");
    printf(c->underline ? "\033[4m" : "\033[24m");
}


// RESTRICTED TO BE CHANGED ON HOME SCREEN
void change_theme(frame* frame)
{
    THEMES.curThemeIndex = (THEMES.curThemeIndex + 1) % THEMES.numThemes;
    THEMES.curTheme = THEMES.themeList[THEMES.curThemeIndex];

    // Update ALL background colours
    for (int i = 0; i < frame->height; i++) {
        for (int j = 0; j < frame->width; j++) {
            cell* cCell = &frame->matrix[i][j];
            cCell->bg = THEMES.curTheme.background;
        }
    }

    load_boarder(frame);
    load_top_banner(frame);
    load_commands(frame);
    load_theme_name(frame);

    frame->changed = true;
}

void clear_frame(frame* frame)
{
    for (int i = 0; i < frame->height; i++) {
        for (int j = 0; j < frame->width; j++) {
            cell tmp = default_cell();
            frame->matrix[i][j] = tmp;
        }
    }
    frame->changed = true;
}

void render_screen(Screen screen, frame* back)
{
    clear_frame(back);

    switch (screen) {
        case SCREEN_MAIN_MENU:
            load_boarder(back);
            load_top_banner(back);
            load_commands(back);
            load_theme_name(back);
            break;

        case SCREEN_HOST:
            break;

        case SCREEN_JOIN:
            break;

        case SCREEN_CHAT:
            load_chat_border(back);
            load_chat_commands(back);
            break;
    }
}

//////////// MAIN MENU ////////////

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
            cell* cellPtr = &frame->matrix[i + 3][start + j];
            cellPtr->c = banner[i][j];
            cellPtr->fg = THEMES.curTheme.banner;
            cellPtr->bold = true;
        }
    }

    frame->changed = true;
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
            cell* cellPtr = &frame->matrix[2*i + 10][9 + j];
            cellPtr->c = cmds[i][j];
            cellPtr->fg = THEMES.curTheme.text;
        }
    }

    frame->changed = true;
}

void load_boarder(frame* frame)
{
    const char* side[] = {
        "(__  _)",
        "( _ __)",
        "(__  _)",
        "(_ ___)"
    }; 

    const char* topper =  ".-=~=-.";
    const char* bottom = "`-._.-'";
    const char* verts = "-._.-=";

    int rightOffset = frame->width-7;


    int t = 0;
    while (t < frame->width-1) {
        cell* TcellPtr = &frame->matrix[1][t];
        cell* BcellPtr = &frame->matrix[frame->height-2][t];
        TcellPtr->c = verts[t%6];
        TcellPtr->fg = THEMES.curTheme.border;
        BcellPtr->c = verts[t%6];
        BcellPtr->fg = THEMES.curTheme.border;
        t++;
    }

    for (size_t j = 0; j < strlen(topper); j++) {
        cell* LcellPtr = &frame->matrix[0][j];
        LcellPtr->c = topper[j];
        LcellPtr->fg = THEMES.curTheme.border;
        cell* RcellPtr = &frame->matrix[0][j + rightOffset];
        RcellPtr->c = topper[j];
        RcellPtr->fg = THEMES.curTheme.border;
    }
    for (size_t j = 0; j < strlen(bottom); j++) {
        cell* LcellPtr = &frame->matrix[frame->height-1][j];
        LcellPtr->c = bottom[j];
        LcellPtr->fg = THEMES.curTheme.border;
        cell* RcellPtr = &frame->matrix[frame->height-1][j + rightOffset];
        RcellPtr->c = bottom[j];
        RcellPtr->fg = THEMES.curTheme.border;
    }
    for (int i = 1; i < frame->height-1; i++) {
        for (size_t j = 0; j < strlen(side[i % 4]); j++) {
            cell* cellPtr = &frame->matrix[i][j];
            cellPtr->c = side[i % 4][j];
            cellPtr->fg = THEMES.curTheme.border;
        }
        for (size_t j = 0; j < strlen(side[i % 4]); j++) {
            cell* cellPtr = &frame->matrix[i][j+rightOffset];
            cellPtr->c = side[i % 4][j];
            cellPtr->fg = THEMES.curTheme.border;
        }
    }

    frame->changed = true;

}

void load_theme_name(frame* frame)
{
    char name[128]; 
    snprintf(name, sizeof(name), "<Theme: %s>", THEMES.curTheme.name);

    size_t visible_len = strlen(name);

    int rightOffset = frame->width - 10;
    int start = rightOffset - visible_len;

    for (size_t j = 0; j < visible_len; j++) {
        cell* cellPtr = &frame->matrix[frame->height-2][j+start];
        cellPtr->c = name[j];
        cellPtr->fg = THEMES.curTheme.border;
    }

    frame->changed = true;
}


//////////// CHAT MENU ////////////

void load_chat_border(frame* frame)
{
    int w = frame->width;
    int h = frame->height;

    char* colour = THEMES.curTheme.border;

    for (int y = 0; y < h; y++) {
        frame->matrix[y][0].c = '|';
        frame->matrix[y][w-1].c = '|';

        frame->matrix[y][0].fg = colour;
        frame->matrix[y][w-1].fg = colour;
    }

    for (int x = 0; x < w; x++) {
        frame->matrix[0][x].c = '~';
        frame->matrix[0][x].fg = colour;

        frame->matrix[h-1][x].c = '~';
        frame->matrix[h-1][x].fg = colour;

        frame->matrix[h-3][x].c = '~';
        frame->matrix[h-3][x].fg = colour;
    }

    frame->matrix[0][0].c = '+';
    frame->matrix[0][w-1].c = '+';
    frame->matrix[h-1][0].c = '+';
    frame->matrix[h-1][w-1].c = '+';
    frame->matrix[h-3][0].c = '+';
    frame->matrix[h-3][w-1].c = '+';

    frame->changed = true;
}

void load_chat_commands(frame* frame)
{
    char* colour = THEMES.curTheme.text;

    char* quitCmd = "<Quit>";

    frame->matrix[0][3].bold = true;
    for (size_t i = 0; i < strlen(quitCmd); i++){
        frame->matrix[0][i+2].c = quitCmd[i];
        frame->matrix[0][i+2].fg = colour;
    }
}

void load_main_chatbox(frame* frame, TextBox* box)
{
    if (box->size == 0) return;

    int w = frame->width - 4;
    int top = 2;
    int bottom = frame->height - 4;
    int available = bottom - top + 1;

    if (w <= 0 || available <= 0) return;

    // Calculate total number of lines in history
    int totalLines = 0;

    for (int m = 0; m < box->size; m++) {

        int index = (box->head + m) % box->maxSize;

        int userLen = strlen(box->messages[index].user) + 2;
        int messageLen = strlen(box->messages[index].message);

        int length = userLen + messageLen;

        totalLines += (length + w - 1) / w;
    }

    int line;
    if (totalLines <= available) {
        // attach to the top
        line = top;
    } else {
        line = bottom - totalLines + 1;
    }

    // Start at oldest message
    int index = box->head;

    for (int m = 0; m < box->size; m++) {

        char* user = box->messages[index].user;
        char* msg = box->messages[index].message;

        if (!user || !msg) {
            index = (index + 1) % box->maxSize;
            continue;
        }

        int userLen = strlen(user) + 2;
        int messageLen = strlen(msg);
        int totalLen = userLen + messageLen;

        char* message = malloc(totalLen + 1);
        if (!message) return;

        snprintf(message, totalLen + 1, "%s> %s", user, msg);

        int lines = (totalLen + w - 1) / w;

        for (int i = 0; i < lines; i++) {

            int screenLine = line + i;

            if (screenLine >= top && screenLine <= bottom) {

                for (int j = 0; j < w; j++) {

                    int pos = i * w + j;

                    frame->matrix[screenLine][j + 2].c =
                        (pos < totalLen) ? message[pos] : ' ';
                }
            }
        }

        free(message);

        line += lines;
        index = (index + 1) % box->maxSize;

        // No more visible space
        if (line > bottom) break;
    }

    frame->changed = true;
}

void render_input_box(frame* frame, char* input, int boxWidth, int y, int x, bool cursor)
{
    int width = (frame->width - x - 2 < boxWidth)
          ? frame->width - x - 2
          : boxWidth;

    // toaccount for the cursor
    width--;

    char* colour = THEMES.curTheme.text;

    // Clear the input line
    for (int i = 0; i < width+1; i++) {
        frame->matrix[y][x + i].c = ' ';
    }

    // Draw current input
    int len = strlen(input);

    // first, find how many chars to show
    int offset = (width < len)
          ? len - width
          : 0;


    for (int i = 0; i < len && i < width; i++) {
        frame->matrix[y][x + i].c = input[i + offset];
        frame->matrix[y][x + i].fg = colour;
    }

    int cIndex = (width < len)
          ? width
          : len;

    if (cursor) {
        frame->matrix[y][x + cIndex].c = '|';
        frame->matrix[y][x + cIndex].fg = colour;
    }

    frame->changed = true;
}