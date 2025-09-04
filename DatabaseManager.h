#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "sqlite3.h"

// Structure to hold provider information
struct ProviderInfo {
    std::string guid;
    std::string name;
    std::string description;
    std::string apiKey;
    std::string apiEndpoint;
};

// Structure to hold model information
struct ModelInfo {
    std::string guid;
    std::string providerGuid;
    std::string name;
    std::string description;
    std::string costPer1MTokens;
    std::string isAvailable;
};

// Structure to hold chat header information
struct ChatHeader {
    std::string guid;
    std::string description;
    std::string systemContent;
    std::string provider;
    std::string model;
    int lastPosition;  // Last position used in chat details
};

// Structure to hold chat detail information
struct ChatDetail {
    std::string guid;
    std::string headerGuid;
    int position;
    std::string role;
    std::string content;
    int processed;  // 0 = not processed, 1 = processed
};

// Structure to hold usage information
struct UsageInfo {
    std::string guid;
    std::string chatDetailGuid;
    std::string providerName;
    std::string modelName;
    int promptTokens;
    int completionTokens;
    int totalTokens;
    double cost;
};

/**
 * DatabaseManager class for interacting with the SQLite database.
 * Handles connections, queries, and CRUD operations for providers and models.
 */
class DatabaseManager {
private:
    sqlite3* db;

public:
    /**
     * Constructor.
     */
    DatabaseManager();
    
    /**
     * Destructor. Ensures the database connection is closed.
     */
    ~DatabaseManager();
    
    /**
     * Connects to the SQLite database.
     * 
     * @param dbPath Path to the SQLite database file
     * @return true if connection successful, false otherwise
     */
    bool connect(const char* dbPath);
    
    /**
     * Disconnects from the SQLite database.
     * 
     * @return true if disconnection successful, false otherwise
     */
    bool disconnect();
    
    /**
     * Retrieves provider information by GUID.
     * 
     * @param guid The GUID of the provider to retrieve
     * @return ProviderInfo structure with provider data, or empty structure if not found
     */
    ProviderInfo getProviderByGUID(const char* guid);
    
    /**
     * Retrieves provider information by name.
     *
     * @param name The name of the provider to retrieve
     * @return ProviderInfo structure with provider data, or empty structure if not found
     */
    ProviderInfo getProviderByName(const char* name);
    
    /**
     * Deletes all models associated with a specific provider.
     * 
     * @param providerGuid The GUID of the provider whose models should be deleted
     * @return true if deletion successful, false otherwise
     */
    bool deleteModelsByProviderGUID(const char* providerGuid);
    
    /**
     * Adds a new model to the database.
     * 
     * @param model The ModelInfo structure containing model data
     * @return true if addition successful, false otherwise
     */
    bool addModel(const ModelInfo& model);
    
    /**
     * Retrieves chat header information by GUID.
     * 
     * @param guid The GUID of the chat header to retrieve
     * @return ChatHeader structure with header data, or empty structure if not found
     */
    ChatHeader getChatHeaderByGUID(const char* guid);
    
    /**
     * Retrieves all chat details associated with a specific chat header.
     * 
     * @param headerGuid The GUID of the chat header whose details should be retrieved
     * @return Vector of ChatDetail structures with detail data
     */
    std::vector<ChatDetail> getChatDetailsByHeaderGUID(const char* headerGuid);
    
    /**
     * Adds a new chat detail to the database.
     * 
     * @param detail The ChatDetail structure containing detail data
     * @return true if addition successful, false otherwise
     */
    bool addChatDetail(const ChatDetail& detail);
    
    /**
     * Updates the description of a chat header.
     *
     * @param headerGuid The GUID of the chat header to update
     * @param description The new description for the chat header
     * @return true if update successful, false otherwise
     */
    bool updateChatHeaderDescription(const char* headerGuid, const std::string& description);
    
    /**
     * Adds usage information to the database.
     *
     * @param usage The UsageInfo structure containing usage data
     * @return true if addition successful, false otherwise
     */
    bool addUsageInfo(const UsageInfo& usage);
    
    /**
     * Updates the LastPosition of a chat header.
     *
     * @param headerGuid The GUID of the chat header to update
     * @param lastPosition The new LastPosition value
     * @return true if update successful, false otherwise
     */
    bool updateChatHeaderLastPosition(const char* headerGuid, int lastPosition);
    
    /**
     * Updates the processed status of a chat detail.
     *
     * @param detailGuid The GUID of the chat detail to update
     * @param processed The new processed status (0 = not processed, 1 = processed)
     * @return true if update successful, false otherwise
     */
    bool updateChatDetailProcessed(const char* detailGuid, int processed);
};