#include "ClarionChat.h"
#include <iostream>
#include <string>
#include <cstring>

// Simple function to check if a string starts with a prefix
bool startsWith(const std::string& str, const std::string& prefix) {
    return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix) == 0;
}

// Simple function to check if a string contains a substring
bool contains(const std::string& str, const std::string& substr) {
    return str.find(substr) != std::string::npos;
}

int main() {
    std::cout << "Testing GetProviderModelsJson function..." << std::endl;
    
    // Test with OpenAI
    {
        std::cout << "\n=== Testing with OpenAI provider ===" << std::endl;
        const char* providerInfoJson =
            "{"
            "\"Provider\": {"
            "\"name\":\"OpenAI\","
            "\"api_key\":\"sk-your_openai_api_key_here\","
            "\"api_endpoint\":\"https://api.openai.com/v1/\""
            "}"
            "}";
        
        const char* result = GetProviderModelsJson(providerInfoJson);
        std::cout << "Result: " << (result ? result : "NULL") << std::endl;
        
        // Simple check if the result is successful
        std::string resultStr(result ? result : "");
        if (!startsWith(resultStr, "fail:")) {
            std::cout << "Successfully retrieved models!" << std::endl;
            
            // Check if we got default models or API models
            if (contains(resultStr, "gpt-4o") && contains(resultStr, "gpt-3.5-turbo")) {
                std::cout << "WARNING: Likely using default models" << std::endl;
            } else {
                std::cout << "SUCCESS: Likely using API models" << std::endl;
            }
        } else {
            std::cout << "Failed to retrieve models: " << resultStr << std::endl;
        }
    }
    
    // Test with Anthropic
    {
        std::cout << "\n=== Testing with Anthropic provider ===" << std::endl;
        const char* providerInfoJson =
            "{"
            "\"Provider\": {"
            "\"name\":\"Anthropic\","
            "\"api_key\":\"your_anthropic_api_key_here\","
            "\"api_endpoint\":\"https://api.anthropic.com/\""
            "}"
            "}";
        
        const char* result = GetProviderModelsJson(providerInfoJson);
        std::cout << "Result: " << (result ? result : "NULL") << std::endl;
        
        // Simple check if the result is successful
        std::string resultStr(result ? result : "");
        if (!startsWith(resultStr, "fail:")) {
            std::cout << "Successfully retrieved models!" << std::endl;
            
            // Check if we got default models or API models
            if (contains(resultStr, "claude-3-opus-20240229") && contains(resultStr, "claude-3-haiku-20240307")) {
                std::cout << "WARNING: Likely using default models" << std::endl;
            } else {
                std::cout << "SUCCESS: Likely using API models" << std::endl;
            }
        } else {
            std::cout << "Failed to retrieve models: " << resultStr << std::endl;
        }
    }
    
    // Test with Ollama (local provider)
    {
        std::cout << "\n=== Testing with Ollama provider ===" << std::endl;
        const char* providerInfoJson =
            "{"
            "\"Provider\": {"
            "\"name\":\"Ollama\","
            "\"api_key\":\"\","
            "\"api_endpoint\":\"http://localhost:11434/\""
            "}"
            "}";
        
        const char* result = GetProviderModelsJson(providerInfoJson);
        std::cout << "Result: " << (result ? result : "NULL") << std::endl;
        
        // Simple check if the result is successful
        std::string resultStr(result ? result : "");
        if (!startsWith(resultStr, "fail:")) {
            std::cout << "Successfully retrieved models!" << std::endl;
            
            // Check if we got default models or API models
            if (contains(resultStr, "llama3")) {
                std::cout << "WARNING: Likely using default models" << std::endl;
            } else {
                std::cout << "SUCCESS: Likely using API models" << std::endl;
            }
        } else {
            std::cout << "Failed to retrieve models: " << resultStr << std::endl;
        }
    }
    
    // Test with Gemini
    {
        std::cout << "\n=== Testing with Gemini provider ===" << std::endl;
        const char* providerInfoJson =
            "{"
            "\"Provider\": {"
            "\"name\":\"Gemini\","
            "\"api_key\":\"your_gemini_api_key_here\","
            "\"api_endpoint\":\"https://generativelanguage.googleapis.com/v1/\""
            "}"
            "}";
        
        const char* result = GetProviderModelsJson(providerInfoJson);
        std::cout << "Result: " << (result ? result : "NULL") << std::endl;
        
        // Simple check if the result is successful
        std::string resultStr(result ? result : "");
        if (!startsWith(resultStr, "fail:")) {
            std::cout << "Successfully retrieved models!" << std::endl;
            
            // Check if we got default models or API models
            if (contains(resultStr, "gemini-1.0-pro")) {
                std::cout << "WARNING: Likely using default models" << std::endl;
            } else {
                std::cout << "SUCCESS: Likely using API models" << std::endl;
            }
        } else {
            std::cout << "Failed to retrieve models: " << resultStr << std::endl;
        }
    }
    
    // Test with DeepSeek
    {
        std::cout << "\n=== Testing with DeepSeek provider ===" << std::endl;
        const char* providerInfoJson =
            "{"
            "\"Provider\": {"
            "\"name\":\"DeepSeek\","
            "\"api_key\":\"your_deepseek_api_key_here\","
            "\"api_endpoint\":\"https://api.deepseek.com/v1/\""
            "}"
            "}";
        
        const char* result = GetProviderModelsJson(providerInfoJson);
        std::cout << "Result: " << (result ? result : "NULL") << std::endl;
        
        // Simple check if the result is successful
        std::string resultStr(result ? result : "");
        if (!startsWith(resultStr, "fail:")) {
            std::cout << "Successfully retrieved models!" << std::endl;
            
            // Check if we got default models or API models
            if (contains(resultStr, "deepseek-llm")) {
                std::cout << "WARNING: Likely using default models" << std::endl;
            } else {
                std::cout << "SUCCESS: Likely using API models" << std::endl;
            }
        } else {
            std::cout << "Failed to retrieve models: " << resultStr << std::endl;
        }
    }
    
    return 0;
}