#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Simple RNG utility
class RNG {
private:
    static std::random_device rd;
    static std::mt19937 gen;
    static std::uniform_int_distribution<> dis;

public:
    static int roll(int min, int max) {
        std::uniform_int_distribution<> dist(min, max);
        return dist(rd());
    }
    
    static double rollDouble(double min, double max) {
        std::uniform_real_distribution<> dist(min, max);
        return dist(rd());
    }
    
    static bool chance(double percentage) {
        return rollDouble(0.0, 100.0) < percentage;
    }
};

// Console utilities
class Console {
public:
    // Clear screen (cross-platform)
    static void clear() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    // Wait for user input
    static void wait() {
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    
    // Draw a separator line
    static void separator(char c = '=', int width = 60) {
        std::cout << std::string(width, c) << std::endl;
    }
    
    // Draw a box
    static void box(const std::string& title, int width = 60) {
        separator('=', width);
        std::cout << "| " << std::setw(width - 4) << std::left << title << " |" << std::endl;
        separator('=', width);
    }
    
    // Get integer input with validation
    static int getInt(int min = 0, int max = 99999) {
        int input;
        while (!(std::cin >> input) || input < min || input > max) {
            std::cout << "Invalid input. Please enter a number between " 
                      << min << " and " << max << ": ";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        return input;
    }
    
    // Get string input
    static std::string getString() {
        std::string input;
        std::getline(std::cin >> std::ws, input);
        return input;
    }
    
    // Color codes (ANSI)
    static const std::string RED;
    static const std::string GREEN;
    static const std::string BLUE;
    static const std::string YELLOW;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string RESET;
    
    // Print colored text
    static void printColor(const std::string& text, const std::string& color) {
        std::cout << color << text << RESET;
    }
    
    // Progress bar for stats
    static void progressBar(const std::string& label, int current, int max, int width = 20) {
        double percentage = (double)current / max;
        int filled = (int)(width * percentage);
        
        std::cout << label << " [";
        for (int i = 0; i < width; i++) {
            if (i < filled) std::cout << "█";
            else std::cout << "░";
        }
        std::cout << "] " << current << "/" << max << std::endl;
    }
};

// Initialize static members
std::random_device RNG::rd;
std::mt19937 RNG::gen(std::random_device{}());
std::uniform_int_distribution<> RNG::dis;

const std::string Console::RED = "\033[31m";
const std::string Console::GREEN = "\033[32m";
const std::string Console::BLUE = "\033[34m";
const std::string Console::YELLOW = "\033[33m";
const std::string Console::MAGENTA = "\033[35m";
const std::string Console::CYAN = "\033[36m";
const std::string Console::WHITE = "\033[37m";
const std::string Console::RESET = "\033[0m";

#endif // UTILS_H