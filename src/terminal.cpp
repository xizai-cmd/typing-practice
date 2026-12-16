#include "terminal.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {

using InputClock = std::chrono::steady_clock;
constexpr auto noDeadline = InputClock::time_point::max();

int remainingMilliseconds(InputClock::time_point deadline) {
    if (deadline == noDeadline) {
        return -1;
    }

    const auto remaining = deadline - InputClock::now();
    if (remaining <= InputClock::duration::zero()) {
        return 0;
    }
    return static_cast<int>(std::chrono::ceil<std::chrono::milliseconds>(remaining).count());
}

[[noreturn]] void throwTerminalError(const char *operation) {
#ifdef _WIN32
    const auto error = static_cast<int>(GetLastError());
    throw std::system_error(error, std::system_category(), operation);
#else
    const int error = errno;
    throw std::system_error(error, std::generic_category(), operation);
#endif
}

#ifndef _WIN32

struct EscapeSequence {
    enum class Stage { none, prefix, csiStart, parameters, linuxFunctionKey };
    static constexpr auto byteTimeout = std::chrono::milliseconds(30);

    Stage stage = Stage::none;
    InputClock::time_point deadline = noDeadline;

    void start() {
        stage = Stage::prefix;
        deadline = InputClock::now() + byteTimeout;
    }

    bool finish() {
        const bool standalone = stage == Stage::prefix;
        *this = {};
        return standalone;
    }

    // Returns the recognized key when the sequence completes, or 0 otherwise.
    Key consume(int byte) {
        if (stage == Stage::prefix) {
            if (byte == '[') {
                stage = Stage::csiStart;
            } else if (byte == 'O') {
                stage = Stage::parameters;
            } else {
                // An Alt-key combination also starts with Escape.
                finish();
                return 0;
            }
        } else if (stage == Stage::csiStart) {
            if (byte == '[') {
                // Linux virtual consoles use ESC [[ A through ESC [[ E for F1–F5.
                stage = Stage::linuxFunctionKey;
            } else if (byte < 0x20 || byte >= 0x40) {
                return finishFinal(byte);
            } else {
                stage = Stage::parameters;
            }
        } else if (stage == Stage::linuxFunctionKey) {
            finish();
            return 0;
        } else if (stage == Stage::parameters) {
            if (byte < 0x20 || byte >= 0x40) {
                return finishFinal(byte);
            }
        } else {
            return 0;
        }

        deadline = InputClock::now() + byteTimeout;
        return 0;
    }

private:
    Key finishFinal(int byte) {
        Key key = 0;
        switch (byte) {
        case 'A':
            key = keyUp;
            break;
        case 'B':
            key = keyDown;
            break;
        case 'C':
            key = keyRight;
            break;
        case 'D':
            key = keyLeft;
            break;
        default:
            break;
        }
        *this = {};
        return key;
    }
};

#endif

struct InputMode {
    bool active = false;

#ifdef _WIN32
    HANDLE handle = INVALID_HANDLE_VALUE;
    DWORD original = 0;
    Key repeatedKey = 0;
    int remainingRepeats = 0;
#else
    termios original{};
    EscapeSequence escape;
#endif

    void restore() noexcept {
        if (!active) {
            return;
        }

#ifdef _WIN32
        if (!SetConsoleMode(handle, original)) {
            return;
        }
        remainingRepeats = 0;
#else
        if (tcsetattr(STDIN_FILENO, TCSANOW, &original) == -1) {
            return;
        }
        escape = {};
#endif
        active = false;
    }

    ~InputMode() {
        restore();
    }
};

InputMode inputMode;

Key normalizeKey(Key key) {
    if (key == '\r') {
        return '\n';
    }
    return isBackspace(key) ? '\b' : key;
}

#ifdef _WIN32

struct VirtualTerminalOutput {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD original = 0;
    bool enabled = false;
    bool changed = false;

    VirtualTerminalOutput() {
        if (!GetConsoleMode(handle, &original)) {
            return;
        }

        const DWORD mode = original | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        changed = mode != original && SetConsoleMode(handle, mode);
        enabled = mode == original || changed;
    }

    ~VirtualTerminalOutput() {
        if (changed) {
            SetConsoleMode(handle, original);
        }
    }
};

void clearConsoleWindow(HANDLE output) {
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (!GetConsoleScreenBufferInfo(output, &info)) {
        return;
    }

    std::cout.flush();
    const SMALL_RECT window = info.srWindow;
    const SHORT height = static_cast<SHORT>(window.Bottom - window.Top + 1);
    const COORD destination{window.Left, static_cast<SHORT>(window.Top - height)};
    CHAR_INFO blank{};
    blank.Char.UnicodeChar = L' ';
    blank.Attributes = info.wAttributes;

    // Scroll the contents outside the visible window while leaving scrollback intact.
    ScrollConsoleScreenBufferW(output, &window, &window, destination, &blank);
    SetConsoleCursorPosition(output, COORD{window.Left, window.Top});
}

#else

int readByte() {
    unsigned char byte = 0;
    ssize_t count;
    do {
        count = read(STDIN_FILENO, &byte, 1);
    } while (count == -1 && errno == EINTR);

    if (count == -1) {
        throwTerminalError("Read terminal input");
    }
    return count == 0 ? -1 : byte;
}

bool waitForInput(InputClock::time_point deadline) {
    pollfd input{STDIN_FILENO, POLLIN, 0};
    int ready;
    do {
        ready = poll(&input, 1, remainingMilliseconds(deadline));
    } while (ready == -1 && errno == EINTR);

    if (ready == -1) {
        throwTerminalError("Wait for terminal input");
    }
    if (input.revents & POLLNVAL) {
        throw std::system_error(EBADF, std::generic_category(), "Wait for terminal input");
    }
    return ready > 0;
}

#endif

}  // namespace

void enterRawMode() {
    if (inputMode.active) {
        return;
    }

#ifdef _WIN32
    inputMode.handle = GetStdHandle(STD_INPUT_HANDLE);
    if (!GetConsoleMode(inputMode.handle, &inputMode.original)) {
        throwTerminalError("Get terminal input mode");
    }

    const DWORD mode = inputMode.original & ~static_cast<DWORD>(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT |
                                                                ENABLE_PROCESSED_INPUT | ENABLE_VIRTUAL_TERMINAL_INPUT);
    if (!SetConsoleMode(inputMode.handle, mode)) {
        throwTerminalError("Set terminal input mode");
    }
#else
    if (tcgetattr(STDIN_FILENO, &inputMode.original) == -1) {
        throwTerminalError("Get terminal input mode");
    }

    termios mode = inputMode.original;
    mode.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO | ECHONL | ISIG | IEXTEN);
    mode.c_iflag &= ~static_cast<tcflag_t>(IXON | ICRNL | INLCR | IGNCR);
    mode.c_cc[VMIN] = 1;
    mode.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode) == -1) {
        throwTerminalError("Set terminal input mode");
    }
#endif

    inputMode.active = true;
}

void exitRawMode() {
    inputMode.restore();
    if (inputMode.active) {
        throwTerminalError("Restore terminal input mode");
    }
}

Key readKey(int timeoutMs) {
    const auto deadline = timeoutMs < 0 ? noDeadline : InputClock::now() + std::chrono::milliseconds(timeoutMs);

#ifdef _WIN32
    if (inputMode.remainingRepeats != 0) {
        --inputMode.remainingRepeats;
        return inputMode.repeatedKey;
    }

    const HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    while (true) {
        if (timeoutMs > 0 && InputClock::now() >= deadline) {
            return keyTimeout;
        }
        const DWORD waitTime = timeoutMs < 0 ? INFINITE : static_cast<DWORD>(remainingMilliseconds(deadline));
        const DWORD waitResult = WaitForSingleObject(input, waitTime);
        if (waitResult == WAIT_TIMEOUT) {
            return keyTimeout;
        }
        if (waitResult != WAIT_OBJECT_0) {
            throwTerminalError("Wait for terminal input");
        }

        INPUT_RECORD record{};
        DWORD count = 0;
        if (!ReadConsoleInputW(input, &record, 1, &count)) {
            throwTerminalError("Read terminal input");
        }
        if (count == 0) {
            return 0;
        }
        if (record.EventType != KEY_EVENT || !record.Event.KeyEvent.bKeyDown) {
            continue;
        }

        const auto &event = record.Event.KeyEvent;
        if (event.wRepeatCount == 0) {
            continue;
        }

        Key key = 0;
        switch (event.wVirtualKeyCode) {
        case VK_UP:
            key = keyUp;
            break;
        case VK_DOWN:
            key = keyDown;
            break;
        case VK_LEFT:
            key = keyLeft;
            break;
        case VK_RIGHT:
            key = keyRight;
            break;
        default:
            key = static_cast<Key>(event.uChar.UnicodeChar);
            if (key == 0 || key > 0x7f) {
                continue;
            }
            key = normalizeKey(key);
            break;
        }
        inputMode.repeatedKey = key;
        inputMode.remainingRepeats = event.wRepeatCount - 1;
        return inputMode.repeatedKey;
    }
#else
    auto &escape = inputMode.escape;
    while (true) {
        if (timeoutMs > 0 && InputClock::now() >= deadline) {
            return keyTimeout;
        }
        if (!waitForInput(std::min(deadline, escape.deadline))) {
            if (escape.deadline == noDeadline || deadline < escape.deadline) {
                return keyTimeout;
            }
            if (escape.finish()) {
                return '\x1b';
            }
            continue;
        }

        const int byte = readByte();
        if (byte == -1) {
            return escape.finish() ? '\x1b' : 0;
        }
        if (escape.deadline != noDeadline) {
            const Key key = escape.consume(byte);
            if (key != 0) {
                return key;
            }
            continue;
        }
        if (byte == 0 || byte > 0x7f) {
            continue;
        }
        const auto key = static_cast<Key>(byte);
        if (isEscape(key)) {
            escape.start();
            continue;
        }
        return normalizeKey(key);
    }
#endif
}

bool isBackspace(Key key) {
    return key == '\b' || key == 0x7f;
}

bool isEscape(Key key) {
    return key == '\x1b';
}

bool isArrowKey(Key key) {
    return isUpArrow(key) || isDownArrow(key) || isLeftArrow(key) || isRightArrow(key);
}

bool isUpArrow(Key key) {
    return key == keyUp;
}

bool isDownArrow(Key key) {
    return key == keyDown;
}

bool isLeftArrow(Key key) {
    return key == keyLeft;
}

bool isRightArrow(Key key) {
    return key == keyRight;
}

char toChar(Key key) {
    if (key == '\r' || key == '\n') {
        return '\n';
    }
    if (key >= ' ' && key <= '~') {
        return static_cast<char>(key);
    }
    return '\0';
}

void clearScreen() {
#ifdef _WIN32
    const VirtualTerminalOutput output;
    if (output.enabled) {
        std::cout << "\x1b[2J\x1b[H";
    } else {
        clearConsoleWindow(output.handle);
    }
#else
    if (isatty(STDOUT_FILENO)) {
        std::cout << "\x1b[2J\x1b[H";
    }
#endif
    std::cout.flush();
}
