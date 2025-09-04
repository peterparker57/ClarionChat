#include <iostream>
#include <string>
#include "ClarionChat.h"

int main() {
    // Test Gemini provider
    std::cout << "Testing Gemini provider..." << std::endl;
    const char* geminiGuid = "74JE7O7MFLH0DJD9";
    const char* geminiResult = GetProviderModels(geminiGuid);
    std::cout << "Gemini result: " << geminiResult << std::endl;
    
    // Test DeepSeek provider
    std::cout << "\nTesting DeepSeek provider..." << std::endl;
    const char* deepseekGuid = "FMG8VG7EI8N8VKN0";
    const char* deepseekResult = GetProviderModels(deepseekGuid);
    std::cout << "DeepSeek result: " << deepseekResult << std::endl;
    
    return 0;
}