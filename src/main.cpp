#include "interface.hpp"
#include "practice.hpp"
#include "storage.hpp"
#include "terminal.hpp"
#include "types.hpp"

#include <cctype>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

std::mt19937 rng(static_cast<std::mt19937::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()));

int main() {
    loadSettings();
    std::vector<User> users = loadUsers();
    User *user = nullptr;

    while (true) {
        std::size_t option = readOption("ENTRANCE", {"Select User", "Enter User Name", "Exit"}, false);
        clearScreen();
        if (option == 0) {
            if (users.empty()) {
                showMessage("No users available. Please create a new user.\n");
                continue;
            }

            std::vector<std::string> userNames;
            std::vector<std::string> userDetails;
            for (const auto &u : users) {
                userNames.push_back(u.name);
                std::size_t sentencesPracticed = 0, paragraphsPracticed = 0;
                for (const auto &s : u.sentences.exercises) {
                    if (s.practiced) sentencesPracticed++;
                }
                for (const auto &p : u.paragraphs.exercises) {
                    if (p.practiced) paragraphsPracticed++;
                }
                userDetails.push_back("Sentences: " + std::to_string(sentencesPracticed) + " / " +
                                      std::to_string(u.sentences.exercises.size()) +
                                      "\nParagraphs: " + std::to_string(paragraphsPracticed) + " / " +
                                      std::to_string(u.paragraphs.exercises.size()));
            }
            std::size_t userIndex = readOption("SELECT USER", userNames, userDetails);
            if (userIndex == exitOption) {
                continue;
            }
            user = &users[userIndex];
        } else if (option == 1) {
            std::cout << "Enter User Name: ";
            std::string name;
            std::getline(std::cin, name);
            for (auto &u : users) {
                if (u.name == name) {
                    user = &u;
                    break;
                }
            }
            if (user == nullptr) {
                std::cout << "Do you want to create a new user with this name? (Y/n): ";
                std::string response;
                std::getline(std::cin, response);
                if (response != "n" && response != "N") {
                    users.push_back(createUser(name));
                    user = &users.back();
                    saveUsers(users);
                } else {
                    continue;
                }
            } else {
                std::size_t sentencesPracticed = 0, paragraphsPracticed = 0;
                for (const auto &s : user->sentences.exercises) {
                    if (s.practiced) sentencesPracticed++;
                }
                for (const auto &p : user->paragraphs.exercises) {
                    if (p.practiced) paragraphsPracticed++;
                }
                clearScreen();
                std::cout << "Name: " << user->name << "\n";
                std::cout << "Sentences: " << sentencesPracticed << " / " << user->sentences.exercises.size() << "\n";
                std::cout << "Paragraphs: " << paragraphsPracticed << " / " << user->paragraphs.exercises.size()
                          << "\n";
                std::cout << "\nSelect this user? (Y/n): ";
                std::string response;
                std::getline(std::cin, response);
                if (response == "n" || response == "N") {
                    user = nullptr;
                    continue;
                }
            }
        } else if (option == 2) {
            return 0;
        }
        break;
    }

    auto enterExerciseBank = [&](ExerciseBank &bank, const std::string &title) -> void {
        std::string titleLower = title, titleUpper = title;
        for (auto &c : titleLower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        for (auto &c : titleUpper) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

        std::vector<Exercise> &exercises = bank.exercises;

        while (true) {
            std::size_t option = readOption(titleUpper, {"Practice in Order", "Practice Randomly", "Select", "Manage"});
            clearScreen();
            if (option == 0) {
                std::size_t index = 0;
                while (index < exercises.size() && exercises[index].practiced) {
                    index++;
                }
                if (index == exercises.size()) {
                    if (exercises.empty()) {
                        showMessage("No " + titleLower + " available.\n");
                    } else {
                        showMessage("All " + titleLower + " have been practiced.\n");
                    }
                    continue;
                }
                if (enterPractice(exercises[index])) {
                    bank.practiced = true;
                    bank.lastPracticedTitle = exercises[index].title;
                    bank.lastPracticedRecord = exercises[index].lastRecord;
                    saveUsers(users);
                    showPracticeResult(exercises[index]);
                }
                return;
            } else if (option == 1) {
                std::vector<std::size_t> indices;
                for (std::size_t i = 0; i < exercises.size(); i++) {
                    if (!exercises[i].practiced) {
                        indices.push_back(i);
                    }
                }
                if (indices.empty()) {
                    if (exercises.empty()) {
                        showMessage("No " + titleLower + " available.\n");
                    } else {
                        showMessage("All " + titleLower + " have been practiced.\n");
                    }
                    continue;
                }
                std::size_t index = indices[std::uniform_int_distribution<std::size_t>(0, indices.size() - 1)(rng)];
                if (enterPractice(exercises[index])) {
                    bank.practiced = true;
                    bank.lastPracticedTitle = exercises[index].title;
                    bank.lastPracticedRecord = exercises[index].lastRecord;
                    saveUsers(users);
                    showPracticeResult(exercises[index]);
                }
                return;
            } else if (option == 2) {
                if (exercises.empty()) {
                    showMessage("No " + titleLower + " available.\n");
                    continue;
                }

                std::vector<std::string> titles, descriptions;
                for (const auto &e : exercises) {
                    titles.push_back(e.title);

                    std::stringstream ss;
                    if (e.practiced) {
                        ss << "Last Record: " << e.lastRecord.timeInSeconds << "s, " << std::fixed
                           << std::setprecision(2) << e.lastRecord.accuracy * 100.0 << "%"
                           << ", " << std::fixed << std::setprecision(2) << e.lastRecord.speed << " chars/s";
                    } else {
                        ss << "Not practiced yet.";
                    }
                    ss << "\n\nPreview:\n" << e.text.substr(0, 100) << (e.text.size() > 100 ? "..." : "");
                    descriptions.push_back(ss.str());
                }
                std::size_t index = readOption("SELECT " + titleUpper, titles, descriptions);
                if (index == exitOption) {
                    continue;
                }
                if (enterPractice(exercises[index])) {
                    bank.practiced = true;
                    bank.lastPracticedTitle = exercises[index].title;
                    bank.lastPracticedRecord = exercises[index].lastRecord;
                    saveUsers(users);
                    showPracticeResult(exercises[index]);
                }
                return;
            } else if (option == 3) {
                bool modified = false;
                while (true) {
                    std::vector<std::string> options = {"ADD"};
                    std::vector<std::string> descriptions = {"Add a new exercise to this bank."};
                    for (const auto &exercise : exercises) {
                        options.push_back("DELETE: " + exercise.title);
                        descriptions.push_back("Preview:\n" + exercise.text.substr(0, 100) +
                                               (exercise.text.size() > 100 ? "..." : ""));
                    }
                    std::size_t manageOption = readOption("MANAGE " + titleUpper, options, descriptions);
                    clearScreen();
                    if (manageOption == exitOption) {
                        break;
                    } else if (manageOption == 0) {
                        std::cout << "Enter title (\"Untitled\" by default): ";
                        std::string newTitle;
                        std::getline(std::cin, newTitle);
                        if (newTitle.empty()) {
                            newTitle = "Untitled";
                        }

                        std::string newText;
                        while (true) {
                            std::cout << "Enter text:\n";
                            std::getline(std::cin, newText);

                            if (newText.empty()) {
                                std::cout << "Text cannot be empty. Please enter again.\n";
                                continue;
                            }

                            bool hasNonPrintable = false;
                            for (char c : newText) {
                                if (!std::isprint(static_cast<unsigned char>(c))) {
                                    hasNonPrintable = true;
                                    break;
                                }
                            }
                            if (hasNonPrintable) {
                                std::cout << "Text contains non-printable characters. Please enter again.\n";
                                continue;
                            }

                            break;
                        }

                        exercises.emplace_back(newTitle, newText);
                        modified = true;
                    } else {
                        std::cout << exercises[manageOption - 1].text << "\n\n";
                        std::cout << "Are you sure you want to delete \"" << exercises[manageOption - 1].title
                                  << "\"? (y/N): ";
                        std::string response;
                        std::getline(std::cin, response);
                        if (response != "y" && response != "Y") {
                            continue;
                        }
                        exercises.erase(exercises.begin() + static_cast<std::ptrdiff_t>(manageOption - 1));
                        modified = true;
                    }
                }
                if (modified) {
                    saveUsers(users);
                }
            } else if (option == exitOption) {
                return;
            }
        }
    };

    while (true) {
        std::size_t option = readOption("MENU", {"Sentence Bank", "Paragraph Bank", "View Statistics", "Exit"}, false);
        clearScreen();
        if (option == 0) {
            enterExerciseBank(user->sentences, "Sentences");
        } else if (option == 1) {
            enterExerciseBank(user->paragraphs, "Paragraphs");
        } else if (option == 2) {
            std::size_t sentencesPracticed = 0, paragraphsPracticed = 0;
            for (const auto &s : user->sentences.exercises) {
                if (s.practiced) sentencesPracticed++;
            }
            for (const auto &p : user->paragraphs.exercises) {
                if (p.practiced) paragraphsPracticed++;
            }
            std::stringstream ss;
            ss << "User: " << user->name << "\n\n";
            ss << "Sentences: " << sentencesPracticed << " / " << user->sentences.exercises.size() << "\n";
            if (user->sentences.practiced) {
                ss << "Last Practiced Sentence: " << user->sentences.lastPracticedTitle << "\n";
                ss << "- Time: " << user->sentences.lastPracticedRecord.timeInSeconds << "s\n";
                ss << "- Accuracy: " << std::fixed << std::setprecision(2)
                   << user->sentences.lastPracticedRecord.accuracy * 100.0 << "%\n";
                ss << "- Speed: " << std::fixed << std::setprecision(2) << user->sentences.lastPracticedRecord.speed
                   << " chars/s\n";
            }
            ss << "\nParagraphs: " << paragraphsPracticed << " / " << user->paragraphs.exercises.size() << "\n";
            if (user->paragraphs.practiced) {
                ss << "Last Practiced Paragraph: " << user->paragraphs.lastPracticedTitle << "\n";
                ss << "- Time: " << user->paragraphs.lastPracticedRecord.timeInSeconds << "s\n";
                ss << "- Accuracy: " << std::fixed << std::setprecision(2)
                   << user->paragraphs.lastPracticedRecord.accuracy * 100.0 << "%\n";
                ss << "- Speed: " << std::fixed << std::setprecision(2) << user->paragraphs.lastPracticedRecord.speed
                   << " chars/s\n";
            }
            showMessage(ss.str(), "STATISTICS");
        } else if (option == 3) {
            break;
        }
    }

    return 0;
}
