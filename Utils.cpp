#include "Utils.h"
#include <random>
#include <algorithm>
#include <cctype>

std::string Utils::generateGUID() {
    static const char alphanum[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, sizeof(alphanum) - 2); // -2 to exclude the null terminator
    
    std::string guid;
    guid.reserve(16);
    
    for (int i = 0; i < 16; ++i) {
        guid += alphanum[dis(gen)];
    }
    
    return guid;
}

std::string Utils::trimString(const std::string& str) {
    auto start = std::find_if_not(str.begin(), str.end(), [](unsigned char c) {
        return std::isspace(c);
    });
    
    auto end = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char c) {
        return std::isspace(c);
    }).base();
    
    return (start < end) ? std::string(start, end) : std::string();
}