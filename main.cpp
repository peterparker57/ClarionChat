#include "ClarionChat.h"
#include <iostream>
#include <string>

#ifdef CLARION_CHAT_TEST
int main(int argc, char* argv[]) {
    std::cout << "ClarionChat Test Application" << std::endl;
    std::cout << "===========================" << std::endl;
    
    if (argc < 2) {
        std::cout << "Usage: ClarionChatTest <command> [parameters]" << std::endl;
        std::cout << "Commands:" << std::endl;
        std::cout << "  getmodels <provider_guid> - Test GetProviderModels" << std::endl;
        std::cout << "  sendmessage <chat_header_guid> - Test SendChatMessage" << std::endl;
        std::cout << "Examples:" << std::endl;
        std::cout << "  ClarionChatTest getmodels ASOPELDURYCVLOPA" << std::endl;
        std::cout << "  ClarionChatTest sendmessage JV5JFWC5IIW2Z60Z" << std::endl;
        return 1;
    }
    
    std::string command = argv[1];
    
    if (command == "getmodels" && argc > 2) {
        std::string providerGuid = argv[2];
        std::cout << "Testing GetProviderModels with GUID: " << providerGuid << std::endl;
        
        const char* result = GetProviderModels(providerGuid.c_str());
        std::cout << "Result: " << result << std::endl;
        
        // In a real application, we would free the memory allocated by CoTaskMemAlloc
        // CoTaskMemFree((LPVOID)result);
    }
    else if (command == "sendmessage" && argc > 2) {
        std::string chatHeaderGuid = argv[2];
        std::cout << "Testing SendChatMessage with Chat Header GUID: " << chatHeaderGuid << std::endl;
        
        const char* result = SendChatMessage(chatHeaderGuid.c_str());
        std::cout << "Result: " << result << std::endl;
        
        // In a real application, we would free the memory allocated by CoTaskMemAlloc
        // CoTaskMemFree((LPVOID)result);
    }
    else {
        std::cout << "Invalid command or missing parameters." << std::endl;
        std::cout << "Usage: ClarionChatTest <command> [parameters]" << std::endl;
        std::cout << "Run without parameters for more information." << std::endl;
        return 1;
    }
    
    return 0;
}
#endif