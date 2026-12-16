#pragma once

#include "types.hpp"
#include <vector>
#include <string>
#include <utility>

constexpr size_t exitOption = static_cast<size_t>(-1);

size_t readOption(const std::string &title, const std::vector<std::string> &options,
                  const std::vector<std::string> &descriptions, bool allowExit = true);
size_t readOption(const std::string &title, const std::vector<std::string> &options, bool allowExit = true);

void showMessage(const std::string &message, const std::string &title = "");