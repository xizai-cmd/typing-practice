#include "practice.hpp"
#include "interface.hpp"
#include "terminal.hpp"
#include "types.hpp"

#include <cassert>
#include <cctype>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include <termcolor/termcolor.hpp>

bool enterPractice(Exercise &exercise) {
    enterRawMode();
    const std::string &text = exercise.text;
    std::string enteredText;
    std::chrono::steady_clock::time_point startTime;
    bool started = false;
    while (true) {
        clearScreen();
        std::cout << termcolor::on_white << termcolor::bright_grey << "PRACTICE" << termcolor::reset << "  "
                  << termcolor::bright_grey << "Press ESC to exit" << termcolor::reset << "\n\n";
        assert(enteredText.size() <= text.size());

        if (started) {
            // Display time elapsed
            std::chrono::duration elapsedTime = std::chrono::steady_clock::now() - startTime;
            std::cout << "Time: " << std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count() << "s\n";

            // Display accuracy
            std::size_t correctChars = 0;
            for (std::size_t i = 0; i < enteredText.size(); i++) {
                if (enteredText[i] == text[i]) {
                    correctChars++;
                }
            }
            const double length = static_cast<double>(enteredText.size());
            const double accuracy = enteredText.empty() ? 1.0 : static_cast<double>(correctChars) / length;
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Accuracy: " << accuracy * 100.0 << "% ";
            std::cout << "(" << correctChars << "/" << enteredText.size() << ")\n";

            // Display speed (characters per second)
            auto timeInMs = std::chrono::duration_cast<std::chrono::milliseconds>(elapsedTime).count();
            double speed = (timeInMs > 0) ? (length / static_cast<double>(timeInMs) * 1000.0) : 0.0;
            std::cout << "Speed: " << speed << " chars/s\n";

            // Display text
            std::cout << '\n';
            for (std::size_t i = 0; i < text.size(); i++) {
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
                    std::cout << termcolor::on_bright_white << termcolor::bright_grey << text[i] << termcolor::reset;
                } else {
                    std::cout << termcolor::bright_grey << text[i];
                }
            }

            std::cout << termcolor::reset << "\n\n";
            std::cout.flush();

            if (enteredText.size() == text.size()) {
                exitRawMode();
                break;
            }
        } else {
            std::cout << "\n\nStart typing to begin...\n\n";
            std::cout << termcolor::bright_grey << text << termcolor::reset << "\n\n";
            std::cout.flush();
        }

        const Key key = readKey(100);
        if (isEscape(key)) {
            exitRawMode();
            return false;
        } else if (isBackspace(key)) {
            if (!enteredText.empty()) {
                enteredText.pop_back();
            }
        } else {
            char c = toChar(key);
            if (std::isprint(static_cast<unsigned char>(c))) {
                if (!started) {
                    started = true;
                    startTime = std::chrono::steady_clock::now();
                }
                enteredText.push_back(c);
            }
        }
    }

    std::chrono::duration elapsedTime = std::chrono::steady_clock::now() - startTime;
    std::size_t correctChars = 0;
    for (std::size_t i = 0; i < enteredText.size(); i++) {
        if (enteredText[i] == text[i]) {
            correctChars++;
        }
    }
    exercise.practiced = true;
    exercise.lastRecord.timeInSeconds = std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count();
    const double length = static_cast<double>(enteredText.size());
    exercise.lastRecord.accuracy = static_cast<double>(correctChars) / length;
    auto timeInMs = std::chrono::duration_cast<std::chrono::milliseconds>(elapsedTime).count();
    exercise.lastRecord.speed = (timeInMs > 0) ? (length / static_cast<double>(timeInMs) * 1000.0) : 0.0;

    return true;
}

void showPracticeResult(const Exercise &exercise) {
    std::stringstream ss;
    ss << "Practice Completed!\n\n";
    ss << "Title: " << exercise.title << "\n";
    ss << "Time: " << exercise.lastRecord.timeInSeconds << "s\n";
    ss << "Accuracy: " << std::fixed << std::setprecision(2) << exercise.lastRecord.accuracy * 100.0 << "%\n";
    ss << "Speed: " << std::fixed << std::setprecision(2) << exercise.lastRecord.speed << " chars/s\n";
    showMessage(ss.str());
}
