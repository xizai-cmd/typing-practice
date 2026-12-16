#include "interface.hpp"
#include "terminal.hpp"
#include <cctype>
#include <termcolor/termcolor.hpp>

size_t readOption(const std::string &title, const std::vector<std::string> &options, 
                  const std::vector<std::string> &descriptions, bool allowExit) {
    enterRawMode();
    size_t index = 0, page = 1, totalPages = (options.size() + PAGE_SIZE - 1) / PAGE_SIZE;
    while (true) {
        clearScreen();
        std::cout << termcolor::on_white << title << termcolor::reset << "\n";
        std::cout << "Up/Down: Move    ";
        if (totalPages > 1) {
            std::cout << "Left/Right: Page    ";
        }
        std::cout << "Enter: Select    ";
        std::cout << "Number: Quick Select    ";
        if (allowExit) {
            std::cout << termcolor::blue << "ESC: Back" << termcolor::reset;
        }
        std::cout << "\n\n";

        size_t start = (page - 1) * PAGE_SIZE, end = std::min(start + PAGE_SIZE, options.size());
        for (size_t i = start; i < end; i++) {
            std::cout << termcolor::bright_grey << "[" << (i - start + 1) % 10 << "] " << termcolor::reset;
            if (i == index) {
                std::cout << termcolor::on_yellow;
                std::cout << i + 1 << ". " << options[i];
                std::cout << termcolor::reset;
            } else {
                std::cout << i + 1 << ". " << options[i];
            }
            std::cout << "\n";
        }
        if (totalPages > 1) {
            std::cout << '\n' << page << " / " << totalPages << '\n';
        }
        if (!descriptions.empty()) {
            std::cout << "\n" << descriptions[index] << "\n";
        }

        const Key key = readKey();
        if (isUpArrow(key)) {
            if (index > 0) {
                index--;
                if (index < start) {
                    page--;
                }
            }
        } else if (isDownArrow(key)) {
            if (index + 1 < options.size()) {
                index++;
                if (index >= end) {
                    page++;
                }
            }
        } else if (isLeftArrow(key)) {
            if (page > 1) {
                page--;
                index -= PAGE_SIZE;
            }
        } else if (isRightArrow(key)) {
            if (page < totalPages) {
                page++;
                index += PAGE_SIZE;
                if (index >= options.size()) {
                    index = options.size() - 1;
                }
            }
        } else if (isdigit(toChar(key))) {
            const size_t offset = static_cast<size_t>((toChar(key) - '0' + 9) % 10);

            if (start + offset < end) {
                exitRawMode();
                return start + offset;
            }
        } else if (toChar(key) == '\n') {
            exitRawMode();
            return index;
        } else if (allowExit && isEscape(key)) {
            exitRawMode();
            return exitOption;
        }
    }
}

size_t readOption(const std::string &title, const std::vector<std::string> &options, bool allowExit) {
    return readOption(title, options, {}, allowExit);
}



void showMessage(const std::string &message, const std::string &title) {
    clearScreen();
    if (!title.empty()) {
        std::cout << termcolor::on_white << title << termcolor::reset << "\n\n";
    }
    std::cout << message << "\n";
    std::cout << termcolor::bright_grey << "Press any key to continue...\n" << termcolor::reset;
    std::cout.flush();
    enterRawMode();
    readKey();
    exitRawMode();
}