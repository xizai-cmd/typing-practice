#pragma once

#include "types.hpp"

#include <string>
#include <vector>

void loadSettings();

std::vector<User> loadUsers();

void saveUsers(const std::vector<User> &users);

User createUser(const std::string &name);
