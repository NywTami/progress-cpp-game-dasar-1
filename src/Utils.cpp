#include "Utils.h"
#include <cstdlib>
#include <chrono>
#include <thread>
#include <algorithm>

// ANSI Color constants
const std::string Utils::RED = "\033[31m";
const std::string Utils::GREEN = "\033[32m";
const std::string Utils::BLUE = "\033[34m";
const std::string Utils::YELLOW = "\033[33m";
const std::string Utils::MAGENTA = "\033[35m";
const std::string Utils::CYAN = "\033[36m";
const std::string Utils::WHITE = "\033[37m";
const std::string Utils::BOLD = "\033[1m";
const std::string Utils::RESET = "\033[0m";
const std::string Utils::GRAY = "\033[90m";

void Utils::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int Utils::getValidInt(int min, int max, const std::string& prompt) {
    int input;
    while (true) {
        std::cout << prompt;
        std::cin >> input;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << RED << "Invalid input. Please enter a number." << RESET << std::endl;
            continue;
        }
        
        if (input < min || input > max) {
            std::cout << RED << "Please enter a number between " << min << " and " << max << "." << RESET << std::endl;
            continue;
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return input;
    }
}

std::string Utils::getValidString(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        if (input.empty()) {
            std::cout << RED << "Input cannot be empty. Please try again." << RESET << std::endl;
            continue;
        }
        
        return input;
    }
}

bool Utils::confirm(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        if (input.empty()) continue;
        
        input = toLowerCase(input);
        if (input == "y" || input == "yes") return true;
        if (input == "n" || input == "no") return false;
        
        std::cout << RED << "Please enter 'y' or 'n'." << RESET << std::endl;
    }
}

void Utils::printSeparator(char c, int width) {
    std::cout << std::string(width, c) << std::endl;
}

void Utils::printBox(const std::string& title, const std::string& content) {
    printSeparator();
    std::cout << BOLD << title << RESET << std::endl;
    printSeparator();
    std::cout << content << std::endl;
    printSeparator();
}

void Utils::printHeader(const std::string& title) {
    printSeparator();
    std::cout << BOLD << WHITE << title << RESET << std::endl;
    printSeparator();
}

std::string Utils::getHealthBar(int current, int max, int width) {
    std::string bar = "";
    int filled = (current * width) / max;
    
    bar += GREEN + "[";
    for (int i = 0; i < filled; i++) {
        bar += "#";
    }
    for (int i = filled; i < width; i++) {
        bar += "-";
    }
    bar += "]" + RESET;
    
    return bar + " " + std::to_string(current) + "/" + std::to_string(max) + " HP";
}

std::string Utils::getManaBar(int current, int max, int width) {
    std::string bar = "";
    int filled = (current * width) / max;
    
    bar += BLUE + "[";
    for (int i = 0; i < filled; i++) {
        bar += "#";
    }
    for (int i = filled; i < width; i++) {
        bar += "-";
    }
    bar += "]" + RESET;
    
    return bar + " " + std::to_string(current) + "/" + std::to_string(max) + " MP";
}

int Utils::getRandomInt(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(min, max);
    return dis(gen);
}

double Utils::getRandomDouble(double min, double max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(min, max);
    return dis(gen);
}

void Utils::pause() {
    std::cout << "\n" << GRAY << "Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Utils::delay(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

std::string Utils::formatNumber(int num) {
    std::ostringstream oss;
    oss << num;
    return oss.str();
}

std::string Utils::toUpperCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string Utils::toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}
