#pragma once

#include <initializer_list>
#include <string>
#include <utility>

char readOption(const std::initializer_list<std::pair<char, std::string>> &options);

std::string readPassword();