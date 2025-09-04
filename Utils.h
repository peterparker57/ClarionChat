#pragma once

#include <string>

class Utils {
public:
    /**
     * Generates a random 16-character GUID using alphanumeric characters.
     * 
     * @return A 16-character string GUID
     */
    static std::string generateGUID();
    
    /**
     * Trims whitespace from the beginning and end of a string.
     * 
     * @param str The string to trim
     * @return The trimmed string
     */
    static std::string trimString(const std::string& str);
};