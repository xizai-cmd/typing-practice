#include "interface.hpp"
#include "terminal.hpp"
#include <cctype>
#include <termcolor/termcolor.hpp>

char readOption(const std::initializer_list<std::pair<char, std::string>> &options) {
    enterRawMode();
    clearScreen();
    for (const auto &[optionKey, optionName] : options) {
        std::cout << termcolor::on_bright_white << optionKey << '.' << termcolor::reset << ' ' << optionName << "\n";
    }
    while (true) {
        const Key key = readKey();
        for (const auto &[optionKey, optionName] : options) {
            if (toChar(key) == optionKey) {
                exitRawMode();
                return optionKey;
            }
        }
    }
}

std::string readPassword() {
    enterRawMode();
    std::string password;
    while (true) {
        const Key key = readKey();
        if (isBackspace(key)) {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
                std::cout.flush();
            }
        } else if (toChar(key) == '\n') {
            exitRawMode();
            return password;
        } else if (isgraph(toChar(key))) {
            password += toChar(key);
            std::cout << "*";
            std::cout.flush();
        }
    }
}