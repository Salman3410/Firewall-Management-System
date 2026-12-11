
#pragma once

#include <iostream>
#include <string>

namespace FMSColor
{
    // Color constants
    static const char* const RESET  = "\033[0m";

    static const char* const CYAN   = "\033[1;36m";
    static const char* const WHITE  = "\033[1;37m";

    static const char* const GREEN  = "\033[1;32m";
    static const char* const RED    = "\033[1;31m";
    static const char* const YELLOW = "\033[1;33m";

    static const char* const DIM    = "\033[2m";

    // Numbered options: cyan number, white description
    inline void printOption(int number, const std::string& label)
    {
        std::cout << CYAN
                  << number << ". "
                  << WHITE
                  << label
                  << RESET << '\n';
    }

    // Input prompts: white
    inline void printPrompt(const std::string& message)
    {
        std::cout << WHITE
                  << message
                  << RESET;
    }
}
