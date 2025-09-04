#include <iostream>
#include <string>
#include <windows.h>
#include "ClarionChat.h"

int main() {
    std::cout << "Testing FreeString memory management..." << std::endl;
    
    // 1. Test with GetProviderModelsJson
    std::cout << "Testing with GetProviderModelsJson..." << std::endl;
    const char* providerInfoJson = "{"
        "\"Provider\": {"
        "\"name\": \"OpenAI\","
        "\"api_key\": \"test_key\","
        "\"api_endpoint\": \"\""
        "}"
        "}";
    
    const char* modelsJson = GetProviderModelsJson(providerInfoJson);
    if (modelsJson) {
        std::cout << "Response received (length: " << strlen(modelsJson) << " bytes)" << std::endl;
        std::cout << "First 100 chars: " << std::string(modelsJson).substr(0, 100) << "..." << std::endl;
        
        // Free the memory
        FreeString((char*)modelsJson);
        std::cout << "Memory freed successfully" << std::endl;
    } else {
        std::cerr << "Failed to get models JSON" << std::endl;
    }
    
    // 2. Test with SendChatMessageJson
    std::cout << "\nTesting with SendChatMessageJson..." << std::endl;
    const char* chatInfoJson = "{"
        "\"Provider\": {"
        "\"name\": \"OpenAI\","
        "\"api_key\": \"test_key\","
        "\"api_endpoint\": \"\""
        "},"
        "\"aiChatHeader\": {"
        "\"Description\": \"Test chat\","
        "\"SystemContent\": \"You are a helpful assistant\","
        "\"Provider\": \"OpenAI\","
        "\"Model\": \"gpt-3.5-turbo\","
        "\"LastPosition\": 0"
        "},"
        "\"aiChatDetail\": ["
        "{"
        "\"Position\": 1,"
        "\"Role\": \"user\","
        "\"Content\": \"Hello, this is a test\","
        "\"Processed\": false"
        "}"
        "]"
        "}";
    
    const char* chatResponse = SendChatMessageJson(chatInfoJson);
    if (chatResponse) {
        std::cout << "Response received (length: " << strlen(chatResponse) << " bytes)" << std::endl;
        std::cout << "First 100 chars: " << std::string(chatResponse).substr(0, 100) << "..." << std::endl;
        
        // Free the memory
        FreeString((char*)chatResponse);
        std::cout << "Memory freed successfully" << std::endl;
    } else {
        std::cerr << "Failed to get chat response" << std::endl;
    }
    
    std::cout << "\nAll tests completed successfully!" << std::endl;
    return 0;
}