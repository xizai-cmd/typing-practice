#pragma once

#include <cstdint>
#include <string>

using Key = uint32_t;

void enterRawMode();
void exitRawMode();

constexpr Key keyTimeout = static_cast<Key>(-1);

constexpr Key keyUp = 0x110000;
constexpr Key keyDown = 0x110001;
constexpr Key keyLeft = 0x110002;
constexpr Key keyRight = 0x110003;

// A negative timeout waits indefinitely. Zero checks for input without waiting.
// Returns keyTimeout if the timeout expires, or 0 when input ends.
Key readKey(int timeoutMs = -1);

bool isBackspace(Key key);
bool isEscape(Key key);
bool isArrowKey(Key key);
bool isUpArrow(Key key);
bool isDownArrow(Key key);
bool isLeftArrow(Key key);
bool isRightArrow(Key key);

char toChar(Key key);

void clearScreen();
