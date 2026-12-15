#include "theme.h"

// MAKE YOUR THEMESE HERE FOR NOW

#define THEME_DEFAULT { \
    .background = "\033[49m", \
    .banner = "\033[32m", \
    .text = "\033[37m", \
    .border = "\033[37m",  \
    .name = "Classic"  \
}

#define THEME_TOKYO_NEON { \
    .background = "\033[48;2;0;0;0m", \
    .banner = "\033[38;2;255;79;216m", \
    .text = "\033[38;2;190;170;220m", \
    .border = "\033[38;2;126;30;245m", \
    .name = "Tokyo Neon" \
}

#define THEME_GRUVBOX { \
    .background = "\033[48;2;40;40;40m", \
    .banner = "\033[38;2;250;189;47m", \
    .text = "\033[38;2;235;219;178m", \
    .border = "\033[38;2;214;93;14m", \
    .name = "Gruvbox" \
}

#define THEME_NORDIC_PINE { \
    .background = "\033[48;2;23;35;33m", \
    .banner = "\033[38;2;143;188;187m", \
    .text = "\033[38;2;196;212;201m", \
    .border = "\033[38;2;87;115;107m", \
    .name = "Nordic Pine" \
}

#define THEME_VOLCANIC { \
    .background = "\033[48;2;38;24;23m", \
    .banner = "\033[38;2;255;158;100m", \
    .text = "\033[38;2;230;201;168m", \
    .border = "\033[38;2;164;74;66m", \
    .name = "Volcanic" \
}

#define THEME_DUNE { \
    .background = "\033[48;2;232;213;181m", \
    .banner = "\033[38;2;130;65;32m", \
    .text = "\033[38;2;48;35;24m", \
    .border = "\033[38;2;157;105;62m", \
    .name = "Dune" \
}

#define THEME_PORCELAIN { \
    .background = "\033[48;2;240;238;233m", \
    .banner = "\033[38;2;105;55;91m", \
    .text = "\033[38;2;35;31;32m", \
    .border = "\033[38;2;135;91;112m", \
    .name = "Porcelain" \
}

// BUILD THEME LIST

Theme themeList[] = {
    THEME_DEFAULT,
    THEME_TOKYO_NEON,
    THEME_GRUVBOX,
    THEME_NORDIC_PINE,
    THEME_VOLCANIC,
    THEME_DUNE,
    THEME_PORCELAIN
};

// THEME SETTINGS

ThemeSettings THEMES = {
    .themeList     = themeList,
    .numThemes     = sizeof(themeList) / sizeof(Theme),
    .curTheme      = THEME_DEFAULT,
    .curThemeIndex = 0
};