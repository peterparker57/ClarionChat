#include <iostream>
#include <string>
#include "ClarionChat.h"

int main(int argc, char* argv[]) {
    // Use command-line parameter if provided, otherwise use default
    const char* chatHeaderGuid = (argc > 1) ? argv[1] : "U27RTKDDWBB5XFNL";
    
    std::cout << "Testing SendChatMessage..." << std::endl;
    
    std::cout << "Sending message with chat header GUID: " << chatHeaderGuid << std::endl;
    const char* response = SendChatMessage(chatHeaderGuid);
    
    std::cout << "\nResponse from AI:" << std::endl;
    std::cout << "------------------------" << std::endl;
    std::cout << response << std::endl;
    std::cout << "------------------------" << std::endl;
    
    // Check if any usage information was recorded
    std::cout << "\nChecking for usage information in the database..." << std::endl;
    
    return 0;
}