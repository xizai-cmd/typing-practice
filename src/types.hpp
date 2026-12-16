#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

inline std::size_t PAGE_SIZE = 5;

struct Record {
    long long timeInSeconds = 0;
    double accuracy = 0.0;
    double speed = 0.0;
};

struct Exercise {
    std::string title;
    std::string text;
    bool practiced = false;
    Record lastRecord;

    Exercise() = default;
    Exercise(std::string title, std::string text) : title(std::move(title)), text(std::move(text)) {}
};

struct ExerciseBank {
    std::vector<Exercise> exercises;
    bool practiced = false;
    std::string lastPracticedTitle;
    Record lastPracticedRecord;
};

struct User {
    std::string name;
    ExerciseBank sentences, paragraphs;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Record, timeInSeconds, accuracy, speed)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Exercise, title, text, practiced, lastRecord)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ExerciseBank, exercises, practiced, lastPracticedTitle, lastPracticedRecord)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(User, name, sentences, paragraphs)
