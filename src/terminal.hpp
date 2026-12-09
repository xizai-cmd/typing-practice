#pragma once

#include <cstdint>
#include <string>

using Key = uint32_t;

void enterRawMode();
void exitRawMode();

inline constexpr Key keyTimeout = static_cast<Key>(-1);

// A negative timeout waits indefinitely. Zero checks for input without waiting.
// Returns keyTimeout if the timeout expires, or 0 when input ends.
Key readKey(int timeoutMs = -1);

bool isBackspace(Key key);
bool isEscape(Key key);

char toChar(Key key);

void clearScreen();
