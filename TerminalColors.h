#pragma once
#include <iostream>
#include <string>

namespace FMSColor
{
    // TERMINAL COLORS
    static const char* const RESET  = "\033[0m";

    static const char* const CYAN   = "\033[1;36m";
    static const char* const WHITE  = "\033[1;37m";

    static const char* const GREEN  = "\033[1;32m";
    static const char* const RED    = "\033[1;31m";
    static const char* const YELLOW = "\033[1;33m";

    static const char* const DIM    = "\033[2m";

    // SIMPLE DIVIDER
    inline void printDivider()
    {
        std::cout << DIM
                  << "----------------------------------------"
                  << RESET << '\n';
    }

    // MAIN MENU HEADER
    inline void printMainHeader()
    {
        std::cout << "\n"
                  << CYAN
                  << "FMS"
                  << DIM << " / "
                  << RESET
                  << WHITE << "MAIN MENU"
                  << RESET << '\n';

        printDivider();
    }

    // OPERATION / MODULE HEADER
    inline void printModuleHeader(
        const std::string& module,
        const std::string& title
    )
    {
        std::cout << "\n"
                  << CYAN
                  << "FMS"
                  << DIM << " / "
                  << RESET
                  << WHITE << module
                  << RESET << '\n';

        printDivider();

        std::cout << WHITE
                  << title
                  << RESET << '\n';

        printDivider();
    }

    // CYAN NUMBER + WHITE DESCRIPTION
    inline void printOption(
        int number,
        const std::string& label
    )
    {
        std::cout << CYAN
                  << number << ". "
                  << WHITE
                  << label
                  << RESET << '\n';
    }

    // WHITE INPUT PROMPTS
    inline void printPrompt(const std::string& message)
    {
        std::cout << WHITE
                  << message
                  << RESET;
    }

    // SUCCESS - GREEN
    inline void printSuccess(const std::string& message)
    {
        std::cout << GREEN
                  << "[+] " << message
                  << RESET << '\n';
    }

    // ERROR - RED
    inline void printError(const std::string& message)
    {
        std::cout << RED
                  << "[-] " << message
                  << RESET << '\n';
    }

    // WARNING - YELLOW
    inline void printWarning(const std::string& message)
    {
        std::cout << YELLOW
                  << "[!] " << message
                  << RESET << '\n';
    }

    // INFORMATION - CYAN
    inline void printInfo(const std::string& message)
    {
        std::cout << CYAN
                  << "[*] " << message
                  << RESET << '\n';
    }

    // SIMPLE SECTION HEADING
    inline void printSection(const std::string& title)
    {
        std::cout << "\n"
                  << CYAN
                  << title
                  << RESET << '\n';

        printDivider();
    }
}
