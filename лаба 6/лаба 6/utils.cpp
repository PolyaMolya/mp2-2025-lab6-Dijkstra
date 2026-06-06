#include "utils.h"
#include <iostream>
#include <limits>

int safeInputInt(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите целое число.\n";
        }
        else if (value < minVal || value > maxVal) {
            std::cout << "Ошибка: число должно быть от " << minVal << " до " << maxVal << ".\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}