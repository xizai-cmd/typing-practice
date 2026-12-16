#include "storage.hpp"
#include "terminal.hpp"
#include "types.hpp"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include <nlohmann/json.hpp>
#include <termcolor/termcolor.hpp>

using json = nlohmann::json;
using namespace std::chrono_literals;

void loadSettings() {
    if (!std::filesystem::exists("data/settings.json")) {
        std::ofstream out("data/settings.json");
        json j = {{"page_size", PAGE_SIZE}};
        out << j.dump(4);
        out.close();
        return;
    }
    std::ifstream in("data/settings.json");
    json j;
    in >> j;
    std::size_t pageSize = j.value("page_size", PAGE_SIZE);
    if (pageSize > 0 && pageSize <= 10) {
        PAGE_SIZE = pageSize;
    } else {
        std::cout << termcolor::red << "Invalid page_size in settings.json. Using default value of " << PAGE_SIZE
                  << ".\n"
                  << termcolor::reset;
        enterRawMode();
        std::this_thread::sleep_for(2s);
        exitRawMode();
    }
    in.close();
}

std::vector<User> loadUsers() {
    if (!std::filesystem::exists("data/users.json")) return {};
    std::ifstream in("data/users.json");
    json j;
    in >> j;
    in.close();
    return j.get<std::vector<User>>();
}

void saveUsers(const std::vector<User> &users) {
    std::ofstream out("data/users.json");
    json j = users;
    out << j.dump(4);
    out.close();

    std::cout << "User data saved successfully.\n";
    enterRawMode();
    std::this_thread::sleep_for(1s);
    exitRawMode();
}

User createUser(const std::string &name) {
    User user;
    user.name = name;
    std::ifstream in("data/exercises.json");
    if (!in.is_open()) {
        std::cout << termcolor::red << "Missing data/exercises.json\n" << termcolor::reset;
        return user;
    }
    json j;
    in >> j;
    in.close();
    std::vector<std::string> defaultSentences = j.value("sentences", std::vector<std::string>{});
    std::vector<std::string> defaultParagraphs = j.value("paragraphs", std::vector<std::string>{});
    for (std::size_t i = 0; i < defaultSentences.size(); i++) {
        user.sentences.exercises.emplace_back("Sentence " + std::to_string(i + 1), defaultSentences[i]);
    }
    for (std::size_t i = 0; i < defaultParagraphs.size(); i++) {
        user.paragraphs.exercises.emplace_back("Paragraph " + std::to_string(i + 1), defaultParagraphs[i]);
    }
    return user;
}
