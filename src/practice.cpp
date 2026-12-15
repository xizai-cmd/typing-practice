#include "practice.hpp"
#include "interface.hpp"
#include "terminal.hpp"
#include "types.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <chrono>
#include <cassert>
#include <termcolor/termcolor.hpp>

bool enterPractice(Exercise &exercise) {
    enterRawMode();
    const std::string &text = exercise.text;
    std::string enteredText;
    std::chrono::steady_clock::time_point startTime;
    bool started = false;
    while (true) {
        clearScreen();
        std::cout << termcolor::on_white << "PRACTICE" << termcolor::reset << "  "
                  << termcolor::grey << "Press ESC to exit" << termcolor::reset << "\n\n";
        assert(enteredText.size() <= text.size());

        if (started) {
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
                break;
            }
        } else {
            std::cout << "\nPress any key to start...\n\n";
            std::cout << termcolor::grey << text << termcolor::reset << "\n\n";
            std::cout.flush();
        }

        const Key key = readKey(50);
        if (!started && key != keyTimeout) {
            started = true;
            startTime = std::chrono::steady_clock::now();
        }
        if (isEscape(key)) {
            exitRawMode();
            break;
        } else if (isBackspace(key)) {
            if (!enteredText.empty()) {
                enteredText.pop_back();
            }
        } else {
            if (isgraph(toChar(key)) || toChar(key) == ' ') enteredText += toChar(key);
        }
    }

    if (enteredText.size() == text.size()) {
        std::chrono::duration elapsedTime = std::chrono::steady_clock::now() - startTime;
        size_t correctChars = 0;
        for (size_t i = 0; i < enteredText.size(); i++) {
            if (enteredText[i] == text[i]) {
                correctChars++;
            }
        }
        double accuracy = static_cast<double>(correctChars) / enteredText.size();
        exercise.practiced = true;
        exercise.lastRecord.timeInSeconds = std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count();
        exercise.lastRecord.accuracy = accuracy;

        std::stringstream ss;
        ss << termcolor::green << "Practice completed!\n\n" << termcolor::reset;
        ss << "Title: " << exercise.title << "\n";
        ss << "Time: " << exercise.lastRecord.timeInSeconds << "s\n";
        ss << "Accuracy: " << std::fixed << std::setprecision(2) << accuracy * 100.0 << "%\n";
        showMessage(ss.str());

        return true;
    }

    return false;
}