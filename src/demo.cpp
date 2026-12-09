#include "terminal.hpp"
#include "interface.hpp"
#include "practice.hpp"
#include <iostream>

void demoInterface() {
    char option = readOption({{'a', "Option A"}, {'b', "Option B"}, {'c', "Option C"}});
    std::cout << "Selected option: " << option << std::endl;
    std::cout << "Enter password: ";
    std::cout.flush();
    std::string password = readPassword();
    std::cout << "\nPassword entered: " << password << std::endl;
}

void demoPractice() {
    std::string text = "Could you tell me how to get to the nearest train station?";
    enterPractice(text);
}

int main() {
    demoInterface();
    // demoPractice();
    return 0;
}