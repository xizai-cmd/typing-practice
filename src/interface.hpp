#pragma once

#include <cstddef>
#include <string>
#include <vector>

constexpr std::size_t exitOption = static_cast<std::size_t>(-1);

std::size_t readOption(const std::string &title, const std::vector<std::string> &options,
                       const std::vector<std::string> &descriptions, bool allowExit = true);
std::size_t readOption(const std::string &title, const std::vector<std::string> &options, bool allowExit = true);

void showMessage(const std::string &message, const std::string &title = "");
