#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <map>

// Helper to convert strings to lowercase for case-insensitive matching
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

// Maps your exact PowerShell color names to Windows console attribute integers
int getColorCode(const std::string& colorName) {
    static std::map<std::string, int> colors = {
        {"black", 0}, {"darkblue", 1}, {"darkgreen", 2}, {"darkcyan", 3},
        {"darkred", 4}, {"darkmagenta", 5}, {"darkpurple", 5}, {"darkyellow", 6},
        {"gray", 7}, {"darkgray", 8}, {"blue", 9}, {"green", 10},
        {"cyan", 11}, {"red", 12}, {"magenta", 13}, {"purple", 13},
        {"yellow", 14}, {"white", 15}
    };

    auto it = colors.find(colorName);
    if (it != colors.end()) {
        return it->second;
    }
    return -1;
}

int main(int argc, char* argv[]) {
    // Hook into the Windows console output before the help check so it can use colors too
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    WORD default_attributes = 7; // fallback if output is redirected
    if (GetConsoleScreenBufferInfo(hConsole, &consoleInfo)) {
        default_attributes = consoleInfo.wAttributes;
    }
    int default_fg = default_attributes & 0x0F;
    int default_bg = (default_attributes & 0xF0) >> 4;

    if (argc <= 1) {
        auto printColored = [&](const std::string& text, int fg, int bg = -1) {
            int bgCode = (bg == -1) ? default_bg : bg;
            SetConsoleTextAttribute(hConsole, static_cast<WORD>(fg | (bgCode << 4)));
            std::cout << text;
            SetConsoleTextAttribute(hConsole, default_attributes);
            };

        std::cout << R"(
usage: putla [color]your text[/color]

========================
all available colors
========================
black
darkblue
darkgreen
darkcyan
darkred
darkmagenta / darkpurple
darkyellow
gray
darkgray
blue
green
cyan
red
magenta / purple
yellow
white

========================
syntax
========================
example 1, simple color change)";
        std::cout << "\n--------------\n";
        std::cout << "putla ";
        printColored("[white]this is a white text[/white]", getColorCode("white"));
        std::cout << " while this is the default color text. ";
        printColored("[purple]pretty cool, right?[/purple]", getColorCode("purple"));
        std::cout << "\n\n";

        std::cout << "example 2, background color mixed with regular coloring\n";
        std::cout << "--------------\n";
        std::cout << "putla ";
        printColored("[black bg=white]this one has black text with white background.[/bg]",
            getColorCode("black"), getColorCode("white"));
        std::cout << " ";
        printColored("[magenta background=yellow]you'll get the point.[/background]",
            getColorCode("magenta"), getColorCode("yellow"));
        std::cout << " ";
        printColored("[cyan]now for the text without background color.[/cyan]", getColorCode("cyan"));
        std::cout << " don't forget the default color!\n";

        return 0;
    }

    std::string input = "";
    for (int i = 1; i < argc; ++i) {
        input += argv[i];
        if (i < argc - 1) input += " ";
    }

    int current_fg = default_fg;
    int current_bg = default_bg;

    // Parse the input string
    for (size_t i = 0; i < input.length(); ++i) {
        if (input[i] == '[') {
            size_t closeBracket = input.find(']', i);
            if (closeBracket != std::string::npos) {
                std::string tag = input.substr(i + 1, closeBracket - i - 1);
                bool isTagValid = false;

                // Handle closing tags (e.g., [/color], [/bg]) by resetting to terminal defaults
                if (!tag.empty() && tag[0] == '/') {
                    isTagValid = true;
                    current_fg = default_fg;
                    current_bg = default_bg;
                }
                else {
                    // Extract potential foreground and background strings
                    tag = toLower(tag);
                    std::string fg_str = tag;
                    std::string bg_str = "";

                    size_t spacePos = tag.find(' ');
                    if (spacePos != std::string::npos) {
                        fg_str = tag.substr(0, spacePos);
                        std::string rest = tag.substr(spacePos + 1);

                        // Parse "bg=" or "background="
                        size_t eqPos = rest.find('=');
                        if (eqPos != std::string::npos) {
                            std::string key = rest.substr(0, eqPos);
                            if (key == "bg" || key == "background") {
                                bg_str = rest.substr(eqPos + 1);
                            }
                        }
                    }

                    // Look up color codes
                    int fg = getColorCode(fg_str);
                    int bg = getColorCode(bg_str);

                    if (fg != -1 || bg != -1) {
                        isTagValid = true;
                        if (fg != -1) current_fg = fg;
                        if (bg != -1) current_bg = bg;
                    }
                }

                // If a valid tag was found, update console and skip the bracketed text
                if (isTagValid) {
                    SetConsoleTextAttribute(hConsole, current_fg | (current_bg << 4));
                    i = closeBracket;
                    continue;
                }
            }
        }
        // Print regular characters
        std::cout << input[i];
    }

    // Always restore the user's original terminal colors before exiting
    SetConsoleTextAttribute(hConsole, default_attributes);
    std::cout << std::endl;

    return 0;
}