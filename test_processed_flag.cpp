#include <iostream>
#include <string>
#include <windows.h>
#include "ClarionChat.h"
#include "DatabaseManager.h"
#include "Utils.h"

int main() {
    std::cout << "Testing Processed flag implementation..." << std::endl;
    
    // 1. Connect to the database
    DatabaseManager dbManager;
    char currentDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, currentDir);
    std::string dbPath = "clarionai.sqlite";
    std::string fullPath = std::string(currentDir) + "\\" + dbPath;
    
    std::cout << "Attempting to connect to database at: " << fullPath << std::endl;
    if (!dbManager.connect(dbPath.c_str())) {
        std::cerr << "Failed to connect to database at: " << fullPath << std::endl;
        std::cerr << "Please ensure the database file exists and is accessible." << std::endl;
        return 1;
    }
    std::cout << "Connected to database successfully!" << std::endl;
    
    // 2. Get an existing chat header
    const char* chatHeaderGuid = "U27RTKDDWBB5XFNL";  // Updated to the correct chat header GUID
    ChatHeader header = dbManager.getChatHeaderByGUID(chatHeaderGuid);
    if (header.guid.empty()) {
        std::cerr << "Chat header not found" << std::endl;
        return 1;
    }
    
    std::cout << "Using chat header: " << header.guid << " - " << header.description << std::endl;
    
    // 3. Check the current LastPosition in the header
    std::cout << "Current LastPosition in header: " << header.lastPosition << std::endl;
    
    // 4. Add a new chat detail with processed=0
    ChatDetail newDetail;
    newDetail.guid = Utils::generateGUID();
    newDetail.headerGuid = chatHeaderGuid;
    
    // Get the highest position
    std::vector<ChatDetail> existingDetails = dbManager.getChatDetailsByHeaderGUID(chatHeaderGuid);
    newDetail.position = existingDetails.empty() ? 1 : existingDetails.back().position + 1;
    
    newDetail.role = "user";
    newDetail.content = "This is a test message to verify the processed flag implementation.";
    newDetail.processed = 0;  // Explicitly set as unprocessed
    
    if (!dbManager.addChatDetail(newDetail)) {
        std::cerr << "Failed to add new chat detail" << std::endl;
        return 1;
    }
    
    std::cout << "Added new chat detail with GUID: " << newDetail.guid << " and processed=0" << std::endl;
    
    // 4. Call SendChatMessage
    std::cout << "Calling SendChatMessage..." << std::endl;
    const char* response = SendChatMessage(chatHeaderGuid);
    
    std::cout << "\nResponse from AI:" << std::endl;
    std::cout << "------------------------" << std::endl;
    std::cout << response << std::endl;
    std::cout << "------------------------" << std::endl;
    
    // 5. Check if the LastPosition in the header was updated
    ChatHeader updatedHeader = dbManager.getChatHeaderByGUID(chatHeaderGuid);
    std::cout << "Updated LastPosition in header: " << updatedHeader.lastPosition << std::endl;
    
    // After SendChatMessage, the LastPosition should be updated to the position of the response
    // which is newDetail.position + 1
    if (updatedHeader.lastPosition == newDetail.position + 1) {
        std::cout << "SUCCESS: LastPosition was updated correctly to include the response" << std::endl;
    } else {
        std::cout << "FAILURE: LastPosition was not updated correctly (expected " << newDetail.position + 1 << ")" << std::endl;
    }
    
    // 6. Verify that the chat detail is now marked as processed
    ChatDetail updatedDetail;
    std::vector<ChatDetail> updatedDetails = dbManager.getChatDetailsByHeaderGUID(chatHeaderGuid);
    
    bool found = false;
    for (const auto& detail : updatedDetails) {
        if (detail.guid == newDetail.guid) {
            updatedDetail = detail;
            found = true;
            break;
        }
    }
    
    if (!found) {
        std::cerr << "Could not find the chat detail after SendChatMessage" << std::endl;
        return 1;
    }
    
    std::cout << "Chat detail processed status: " << updatedDetail.processed << std::endl;
    if (updatedDetail.processed == 1) {
        std::cout << "SUCCESS: Chat detail was marked as processed" << std::endl;
    } else {
        std::cout << "FAILURE: Chat detail was not marked as processed" << std::endl;
    }
    
    return 0;
}