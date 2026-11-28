#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <random>
#include <iomanip>

// ANSI Color codes (with fallback for Windows older than 10)
#ifdef _WIN32
    #include <windows.h>
#endif

class Utils {
public:
    // Color constants
    static const std::string RED;
    static const std::string GREEN;
    static const std::string BLUE;
    static const std::string YELLOW;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string BOLD;
    static const std::string RESET;
    static const std::string GRAY;

    // Screen management
    static void clearScreen();
    
    // Input validation
    static int getValidInt(int min, int max, const std::string& prompt = "");
    static std::string getValidString(const std::string& prompt = "");
    static bool confirm(const std::string& prompt = "Are you sure? (y/n): ");
    
    // UI formatting
    static void printSeparator(char c = '=', int width = 60);
    static void printBox(const std::string& title, const std::string& content);
    static void printHeader(const std::string& title);
    
    // Progress bars
    static std::string getHealthBar(int current, int max, int width = 20);
    static std::string getManaBar(int current, int max, int width = 20);
    
    // Random number generation
    static int getRandomInt(int min, int max);
    static double getRandomDouble(double min, double max);
    
    // Time
    static void pause();
    static void delay(int milliseconds);
    
    // String formatting
    static std::string formatNumber(int num);
    static std::string toUpperCase(const std::string& str);
    static std::string toLowerCase(const std::string& str);
};

#endif // UTILS_H
