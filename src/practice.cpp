#include "terminal.hpp"
#include <iomanip>
#include <iostream>
#include <chrono>
#include <cassert>
#include <termcolor/termcolor.hpp>

// Returns a pair of (isFinished, (timeInSeconds, accuracy)).
// If escaped, no time or accuracy is returned.
std::pair<bool, std::pair<long long, double>> enterPractice(const std::string &text) {
    enterRawMode();
    std::string enteredText;
    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
    while (true) {
        clearScreen();
        std::cout << termcolor::on_white << "PRACTICE\n\n" << termcolor::reset;
        assert(enteredText.size() <= text.size());

        // Display time elapsed
        std::chrono::duration elapsedTime = std::chrono::steady_clock::now() - startTime;
        std::cout << "Time: " << std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count() << "s\n";

        // Display accuracy
        size_t correctChars = 0;
        for (size_t i = 0; i < enteredText.size(); i++) {
            if (enteredText[i] == text[i]) {
                correctChars++;
            }
        }
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Accuracy: " << (enteredText.empty() ? 1.0 : static_cast<double>(correctChars) / enteredText.size()) * 100.0 << "% ";
        std::cout << "(" << correctChars << "/" << enteredText.size() << ")\n";

        // Display text
        std::cout << '\n';
        for (size_t i = 0; i < text.size(); i++) {
            if (i < enteredText.size()) {
                if (enteredText[i] == text[i]) {
                    std::cout << termcolor::green << text[i];
                } else {
                    if (text[i] == ' ') {
                        std::cout << termcolor::on_red << text[i] << termcolor::reset;
                    } else {
                        std::cout << termcolor::red << text[i];
                    }
                }
            } else if (i == enteredText.size()) {
                std::cout << termcolor::on_bright_white << text[i] << termcolor::reset;
            } else {
                std::cout << termcolor::grey << text[i];
            }
        }
        std::cout << termcolor::reset << "\n\n";
        std::cout.flush();

        if (enteredText.size() == text.size()) {
            exitRawMode();
            return {true, {std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count(), static_cast<double>(correctChars) / enteredText.size()}};
        }

        const Key key = readKey(50);
        if (isEscape(key)) {
            exitRawMode();
            return {false, {0, 0.0}};
        } else if (isBackspace(key)) {
            if (!enteredText.empty()) {
                enteredText.pop_back();
            }
        } else {
            if (isgraph(toChar(key)) || toChar(key) == ' ') enteredText += toChar(key);
        }
    }
}