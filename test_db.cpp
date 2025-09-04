#include "DatabaseManager.h"
#include <iostream>
#include <windows.h>

int main() {
    std::cout << "Testing DatabaseManager..." << std::endl;
    
    DatabaseManager dbManager;
    char currentDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, currentDir);
    std::string dbPath = "clarionai.sqlite";
    std::string fullPath = std::string(currentDir) + "\\" + dbPath;
    
    std::cout << "Attempting to connect to database at: " << fullPath << std::endl;
    if (dbManager.connect(dbPath.c_str())) {
        std::cout << "Connected to database successfully!" << std::endl;
        
        // Test getProviderByGUID
        ProviderInfo provider = dbManager.getProviderByGUID("VY2M7PTLUKE3E7W5");
        if (!provider.guid.empty()) {
            std::cout << "Provider found: " << provider.name << std::endl;
        } else {
            std::cout << "Provider not found." << std::endl;
        }
        
        dbManager.disconnect();
    } else {
        std::cout << "Failed to connect to database." << std::endl;
    }
    
    return 0;
}