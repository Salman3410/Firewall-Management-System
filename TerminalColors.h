
#pragma once

#include <iostream>
#include <string>

namespace FMSColor
{
    static const char* const RESET  = "\033[0m";

    static const char* const CYAN   = "\033[1;36m";
    static const char* const WHITE  = "\033[1;37m";

    static const char* const GREEN  = "\033[1;32m";
    static const char* const RED    = "\033[1;31m";
    static const char* const YELLOW = "\033[1;33m";

    static const char* const DIM    = "\033[2m";

    // Cyan number + White description
    inline void printOption(int number, const std::string& label)
    {
        std::cout << CYAN
                  << number << ". "
                  << WHITE
                  << label
                  << RESET << '\n';
    }

    // White input prompts
    inline void printPrompt(const std::string& message)
    {
        std::cout << WHITE
                  << message
                  << RESET;
    }

    // Success - GREEN
    inline void printSuccess(const std::string& message)
    {
        std::cout << GREEN
                  << "[+] " << message
                  << RESET << '\n';
    }

    // Error - RED
    inline void printError(const std::string& message)
    {
        std::cout << RED
                  << "[-] " << message
                  << RESET << '\n';
    }

    // Warning - YELLOW
    inline void printWarning(const std::string& message)
    {
        std::cout << YELLOW
                  << "[!] " << message
                  << RESET << '\n';
    }

    // Information - CYAN
    inline void printInfo(const std::string& message)
    {
        std::cout << CYAN
                  << "[*] " << message
                  << RESET << '\n';
    }

    // Cyan section heading
    inline void printSection(const std::string& title)
    {
        std::cout << "\n"
                  << CYAN
                  << "========================================\n"
                  << "          " << title << "\n"
                  << "========================================\n"
                  << RESET;
    }
}
