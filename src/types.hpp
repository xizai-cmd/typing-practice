#pragma once

#include <string>
#include <utility>
#include <vector>
#include <nlohmann/json.hpp>

inline size_t PAGE_SIZE = 5;

struct Record {
    long long timeInSeconds = 0;
    double accuracy = 0.0;
};

struct Exercise {
    std::string title;
    std::string text;
    bool practiced = false;
    Record lastRecord;
    
    Exercise() = default;
    Exercise(std::string title, std::string text) : title(title), text(text) {}
};

struct User {
    std::string name;
    std::vector<Exercise> sentences, paragraphs;
    bool practiced = false;
    std::string lastPracticedTitle;
    Record lastPracticedRecord;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Record, timeInSeconds, accuracy)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Exercise, title, text, practiced, lastRecord)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(User, name, sentences, paragraphs, practiced, lastPracticedTitle, lastPracticedRecord)