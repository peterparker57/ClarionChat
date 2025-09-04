#include "ClarionChat.h"
#include "DatabaseManager.h"
#include "ProviderFactory.h"
#include "Provider.h"
#include "Utils.h"
#include "JSON.h"
#include <windows.h>
#include <ole2.h>  // For CoTaskMemAlloc
#include <sstream>
#include <iostream>
#include <stdlib.h>  // For malloc and free

// Forward declarations
std::string escapeJsonString(const std::string& input);

const char* __stdcall GetProviderModels(const char* providerGuid) {
    try {
        std::cout << "GetProviderModels called with GUID: " << providerGuid << std::endl;
        
        // 1. Connect to the database
        DatabaseManager dbManager;
        std::string connectionError;
        
        // First try to connect to the database in the Clarion application directory
        std::string dbPath = "H:\\Dev\\C11Apps\\ClarionAIDemo\\clarionai.sqlite";
        std::cout << "Attempting to connect to database at: " << dbPath << std::endl;
        
        // Check if the file exists before trying to connect
        FILE* file = nullptr;
        fopen_s(&file, dbPath.c_str(), "r");
        if (!file) {
            std::string fileError = "Database file does not exist at: " + dbPath;
            std::cerr << fileError << std::endl;
            connectionError = fileError;
        } else {
            fclose(file);
            std::cout << "Database file exists at: " << dbPath << std::endl;
            
            // Try to connect to the database
            if (!dbManager.connect(dbPath.c_str())) {
                connectionError = "Failed to connect to database at: " + dbPath +
                                 "\nSQLite Error: " + sqlite3_errmsg(nullptr) +
                                 "\nPlease check if the database is locked by another process.";
                std::cerr << connectionError << std::endl;
            }
        }
        
        // If first connection failed, try the current directory
        if (!connectionError.empty()) {
            char currentDir[MAX_PATH];
            GetCurrentDirectoryA(MAX_PATH, currentDir);
            std::string localDbPath = "clarionai.sqlite";
            std::string fullPath = std::string(currentDir) + "\\" + localDbPath;
            
            std::cout << "Failed to connect to Clarion database, trying local database at: " << fullPath << std::endl;
            
            // Check if the local file exists
            FILE* localFile = nullptr;
            fopen_s(&localFile, fullPath.c_str(), "r");  // Use fullPath instead of just the filename
            if (!localFile) {
                std::string localFileError = "Local database file does not exist at: " + fullPath;
                std::cerr << localFileError << std::endl;
                
                // Construct detailed error message with both locations
                std::string errorMsg = std::string("Failed to connect to database at both locations:\n") +
                                      "1. " + dbPath + " - " + connectionError + "\n" +
                                      "2. " + fullPath + " - File does not exist" +
                                      "\nPlease ensure the database file exists and is accessible.";
                std::cout << errorMsg << std::endl;
                return createErrorResponse(errorMsg);
            } else {
                fclose(localFile);
                std::cout << "Local database file exists at: " << fullPath << std::endl;
                
                // Try to connect to the local database
                if (!dbManager.connect(localDbPath.c_str())) {
                    std::string localConnError = "Failed to connect to local database at: " + fullPath +
                                               "\nSQLite Error: " + sqlite3_errmsg(nullptr);
                    std::cerr << localConnError << std::endl;
                    
                    // Construct detailed error message with both locations
                    std::string errorMsg = std::string("Failed to connect to database at both locations:\n") +
                                          "1. " + dbPath + " - " + connectionError + "\n" +
                                          "2. " + fullPath + " - " + localConnError +
                                          "\nPlease ensure the database file exists and is accessible.";
                    std::cout << errorMsg << std::endl;
                    return createErrorResponse(errorMsg);
                }
            }
        }
        
        std::cout << "Successfully connected to database" << std::endl;
        
        // 2. Retrieve provider information
        ProviderInfo providerInfo = dbManager.getProviderByGUID(providerGuid);
        if (providerInfo.guid.empty()) {
            return createErrorResponse("Provider not found");
        }
        
        std::cout << "Provider found: " << providerInfo.name << std::endl;
        
        // 3. Create the appropriate provider using the factory
        Provider* provider = ProviderFactory::createProvider(providerInfo.name);
        if (!provider) {
            return createErrorResponse("Unsupported provider type");
        }
        
        // 4. Set the provider info
        provider->setProviderInfo(providerInfo);
        
        // 5. Get the models from the provider
        std::vector<ModelInfo> models;
        try {
            models = provider->getModels();
        } catch (const std::exception& e) {
            delete provider;
            return createErrorResponse(std::string("Failed to get models: ") + e.what());
        }
        
        std::cout << "Retrieved " << models.size() << " models" << std::endl;
        
        // 6. Delete existing models for this provider
        try {
            if (!dbManager.deleteModelsByProviderGUID(providerGuid)) {
                delete provider;
                return createErrorResponse("Failed to delete existing models");
            }
        } catch (const std::exception& e) {
            delete provider;
            std::string errorMsg = "Failed to delete existing models: ";
            errorMsg += e.what();
            return createErrorResponse(errorMsg);
        }
        
        // 7. Add the new models to the database
        bool allModelsAdded = true;
        for (const auto& model : models) {
            if (!dbManager.addModel(model)) {
                allModelsAdded = false;
                std::cout << "Failed to add model: " << model.name << std::endl;
            } else {
                std::cout << "Added model: " << model.name << std::endl;
            }
        }
        
        // 8. Clean up and return result
        delete provider;
        
        if (!allModelsAdded) {
            return createErrorResponse("Some models could not be added to the database");
        }
        
        return createSuccessResponse();
    } catch (const std::exception& e) {
        return createErrorResponse(std::string("Unexpected error: ") + e.what());
    }
}

const char* __stdcall SendChatMessage(const char* chatHeaderGuid) {
    try {
        std::cout << "SendMessage called with header GUID: " << chatHeaderGuid << std::endl;
        
        // 1. Connect to the database
        DatabaseManager dbManager;
        std::string connectionError;
        
        // First try to connect to the database in the Clarion application directory
        std::string dbPath = "H:\\Dev\\C11Apps\\ClarionAIDemo\\clarionai.sqlite";
        std::cout << "Attempting to connect to database at: " << dbPath << std::endl;
        
        // Check if the file exists before trying to connect
        FILE* file = nullptr;
        fopen_s(&file, dbPath.c_str(), "r");
        if (!file) {
            std::string fileError = "Database file does not exist at: " + dbPath;
            std::cerr << fileError << std::endl;
            connectionError = fileError;
        } else {
            fclose(file);
            std::cout << "Database file exists at: " << dbPath << std::endl;
            
            // Try to connect to the database
            if (!dbManager.connect(dbPath.c_str())) {
                connectionError = "Failed to connect to database at: " + dbPath +
                                 "\nSQLite Error: " + sqlite3_errmsg(nullptr) +
                                 "\nPlease check if the database is locked by another process.";
                std::cerr << connectionError << std::endl;
            }
        }
        
        // If first connection failed, try the current directory
        if (!connectionError.empty()) {
            char currentDir[MAX_PATH];
            GetCurrentDirectoryA(MAX_PATH, currentDir);
            std::string localDbPath = "clarionai.sqlite"; // Local database filename
            std::string fullPath = std::string(currentDir) + "\\" + localDbPath;
            
            std::cout << "Failed to connect to Clarion database, trying local database at: " << fullPath << std::endl;
            
            // Check if the local file exists
            FILE* localFile = nullptr;
            fopen_s(&localFile, fullPath.c_str(), "r");  // Use fullPath instead of just the filename
            if (!localFile) {
                std::string localFileError = "Local database file does not exist at: " + fullPath;
                std::cerr << localFileError << std::endl;
                
                // Construct detailed error message with both locations
                std::string errorMsg = std::string("Failed to connect to database at both locations:\n") +
                                      "1. " + dbPath + " - " + connectionError + "\n" +
                                      "2. " + fullPath + " - File does not exist" +
                                      "\nPlease ensure the database file exists and is accessible.";
                std::cout << errorMsg << std::endl;
                return createErrorResponse(errorMsg);
            } else {
                fclose(localFile);
                std::cout << "Local database file exists at: " << fullPath << std::endl;
                
                // Try to connect to the local database
                if (!dbManager.connect(localDbPath.c_str())) {
                    std::string localConnError = "Failed to connect to local database at: " + fullPath +
                                               "\nSQLite Error: " + sqlite3_errmsg(nullptr);
                    std::cerr << localConnError << std::endl;
                    
                    // Construct detailed error message with both locations
                    std::string errorMsg = std::string("Failed to connect to database at both locations:\n") +
                                          "1. " + dbPath + " - " + connectionError + "\n" +
                                          "2. " + fullPath + " - " + localConnError +
                                          "\nPlease ensure the database file exists and is accessible.";
                    std::cout << errorMsg << std::endl;
                    return createErrorResponse(errorMsg);
                }
            }
        }
        
        std::cout << "Successfully connected to database" << std::endl;
        
        // 2. Retrieve chat header
        ChatHeader header = dbManager.getChatHeaderByGUID(chatHeaderGuid);
        if (header.guid.empty()) {
            return createErrorResponse("Chat header not found");
        }
        
        // 3. Retrieve provider information
        ProviderInfo providerInfo = dbManager.getProviderByName(header.provider.c_str());
        if (providerInfo.guid.empty()) {
            return createErrorResponse("Provider not found: " + header.provider);
        }
        
        // 4. Create provider instance
        Provider* provider = ProviderFactory::createProvider(providerInfo.name);
        if (!provider) {
            return createErrorResponse("Unsupported provider type: " + providerInfo.name);
        }
        
        // 5. Set provider info
        provider->setProviderInfo(providerInfo);
        
        // 6. Retrieve all chat details
        std::vector<ChatDetail> details = dbManager.getChatDetailsByHeaderGUID(chatHeaderGuid);
        
        // 7. Format messages for the provider
        std::vector<ChatMessage> messages;
        
        // Add system message if present
        if (!header.systemContent.empty()) {
            ChatMessage systemMsg;
            systemMsg.role = "system";
            systemMsg.content = header.systemContent;
            messages.push_back(systemMsg);
        }
        
        // Add all messages from chat details
        for (const auto& detail : details) {
            ChatMessage msg;
            msg.role = detail.role;
            msg.content = detail.content;
            messages.push_back(msg);
            
            // Log if this is a new (unprocessed) message
            if (detail.processed == 0) {
                std::cout << "Including new unprocessed message: " << detail.role << std::endl;
            }
        }
        
        // 8. Send message to provider
        std::string response;
        HttpUtils::HttpResponse httpResponse;
        try {
            std::cout << "Using model: " << header.model << std::endl;
            response = provider->sendMessage(header.model, messages);
            
            // Extract usage information
            httpResponse.body = response;
            provider->extractUsageInfo(response, httpResponse);
        } catch (const std::exception& e) {
            delete provider;
            return createErrorResponse(std::string("Failed to send message: ") + e.what());
        }
        
        // 9. Add response to chat details
        ChatDetail responseDetail;
        responseDetail.guid = Utils::generateGUID();
        responseDetail.headerGuid = chatHeaderGuid;
        
        // Use the lastPosition from the header if available, otherwise calculate from details
        int newPosition = 1;
        if (header.lastPosition > 0) {
            newPosition = header.lastPosition + 1;
            std::cout << "Using lastPosition from header: " << header.lastPosition << std::endl;
        } else if (!details.empty()) {
            newPosition = details.back().position + 1;
            std::cout << "Calculated position from details: " << newPosition << std::endl;
        }
        
        responseDetail.position = newPosition;
        responseDetail.role = "assistant";
        responseDetail.content = response;
        responseDetail.processed = 0;  // New response is initially unprocessed
        
        if (!dbManager.addChatDetail(responseDetail)) {
            delete provider;
            return createErrorResponse("Failed to save response");
        }
        // 9.5. Store usage information
        try {
            UsageInfo usage;
            usage.guid = Utils::generateGUID();
            usage.chatDetailGuid = responseDetail.guid;
            usage.providerName = providerInfo.name;
            usage.modelName = header.model;
            usage.promptTokens = httpResponse.promptTokens;
            usage.completionTokens = httpResponse.completionTokens;
            usage.totalTokens = httpResponse.totalTokens;
            usage.cost = httpResponse.cost;
            
            if (!dbManager.addUsageInfo(usage)) {
                std::cerr << "Failed to save usage information" << std::endl;
                // Continue anyway, this is not critical
            } else {
                std::cout << "Saved usage information: " << usage.totalTokens << " tokens, $" << usage.cost << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Exception storing usage info: " << e.what() << std::endl;
            // Continue anyway, this is not critical
        }
        
        // Mark all chat details as processed
        for (const auto& detail : details) {
            if (detail.processed == 0) {
                if (!dbManager.updateChatDetailProcessed(detail.guid.c_str(), 1)) {
                    std::cerr << "Failed to mark chat detail as processed: " << detail.guid << std::endl;
                    // Continue anyway, this is not critical
                } else {
                    std::cout << "Marked chat detail as processed: " << detail.guid << std::endl;
                }
            }
        }
        
        // Also mark the new response as processed
        if (!dbManager.updateChatDetailProcessed(responseDetail.guid.c_str(), 1)) {
            std::cerr << "Failed to mark response as processed: " << responseDetail.guid << std::endl;
            // Continue anyway, this is not critical
        } else {
            std::cout << "Marked response as processed: " << responseDetail.guid << std::endl;
        }
        
        // 10. Generate a headline for the chat
        try {
            // Create a new message asking for a headline
            std::vector<ChatMessage> headlineMessages;
            
            // Check if we're using Ollama to optimize the headline generation
            bool isOllama = (providerInfo.name == "Ollama");
            
            // Add system message for headline generation - shorter for Ollama
            ChatMessage systemMsg;
            systemMsg.role = "system";
            if (isOllama) {
                systemMsg.content = "Create concise headlines.";
            } else {
                systemMsg.content = "You are a helpful assistant that creates concise, descriptive headlines.";
            }
            headlineMessages.push_back(systemMsg);
            
            // Add user message with the prompt and response - simplified for Ollama
            ChatMessage userMsg;
            userMsg.role = "user";
            if (isOllama) {
                userMsg.content = "Create a headline (max 30 chars) for: User: " +
                                   details.back().content.substr(0, 100) + "...";
            } else {
                userMsg.content = "Based on this conversation, create a short, descriptive headline (max 50 characters) that summarizes what the chat is about:\n\nUser: " +
                                   details.back().content + "\n\nAssistant: " + response;
            }
            headlineMessages.push_back(userMsg);
            
            // Send the headline request
            std::string headline = provider->sendMessage(header.model, headlineMessages);
            
            // Trim the headline if it's too long
            if (headline.length() > 50) {
                headline = headline.substr(0, 47) + "...";
            }
            
            // Update the chat header description with the headline
            std::cout << "Generated headline: " << headline << std::endl;
            dbManager.updateChatHeaderDescription(chatHeaderGuid, headline);
        } catch (const std::exception& e) {
            // If headline generation fails, just log the error and continue
            std::cerr << "Error generating headline: " << e.what() << std::endl;
        }
        
        // 11. Clean up and return result
        delete provider;
        
        // Return the original response content (not the headline)
        return createContentResponse(response);
    } catch (const std::exception& e) {
        return createErrorResponse(std::string("Unexpected error: ") + e.what());
    }
}

// Implementation of FreeString function to free memory allocated by DLL functions
DLL_EXPORT void __stdcall FreeString(char* str) {
    if (str) {
        free(str);
    }
}

// Helper function to create a success response
// NOTE: Memory must be freed by caller using FreeString
const char* createSuccessResponse() {
    char* result = (char*)malloc(8);
    if (!result) {
        return nullptr;
    }
    strcpy_s(result, 8, "success");
    return result;
}

// Helper function to create an error response
// NOTE: Memory must be freed by caller using FreeString
const char* createErrorResponse(const std::string& errorMessage) {
    // Get current time for the error log
    time_t now = time(0);
    struct tm timeinfo;
    char timeBuffer[80];
    localtime_s(&timeinfo, &now);
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    
    // Create a detailed error message with timestamp
    std::string detailedError = "fail: [" + std::string(timeBuffer) + "] " + errorMessage;
    
    // Log the error to console
    std::cerr << "ERROR: " << detailedError << std::endl;
    
    // Allocate memory for the result
    size_t len = detailedError.length() + 1;
    char* result = (char*)malloc(len);
    if (!result) {
        return nullptr;
    }
    strcpy_s(result, len, detailedError.c_str());
    return result;
}

// Helper function to create a response with content
// NOTE: Memory must be freed by caller using FreeString
const char* createContentResponse(const std::string& content) {
    // Ensure we allocate enough memory for the string plus null terminator
    size_t len = content.length() + 1;
    
    // Log the allocation size
    std::cout << "Allocating " << len << " bytes for response" << std::endl;
    
    // Allocate memory using malloc (which can be freed by the caller using FreeString)
    char* result = (char*)malloc(len);
    if (!result) {
        std::cerr << "Memory allocation failed!" << std::endl;
        return nullptr;
    }
    
    // Copy the string to the allocated memory
    memset(result, 0, len); // Zero out the memory first
    strcpy_s(result, len, content.c_str());
    
    // Ensure null termination
    result[len - 1] = '\0';
    
    // Log success
    std::cout << "Successfully created content response of length " << content.length() << std::endl;
    
    return result;
}

// Helper function to escape JSON strings
std::string escapeJsonString(const std::string& input) {
    std::string output;
    output.reserve(input.length() * 2); // Reserve space to avoid reallocations
    
    for (char c : input) {
        switch (c) {
            case '\"': output += "\\\""; break;
            case '\\': output += "\\\\"; break;
            case '\b': output += "\\b"; break;
            case '\f': output += "\\f"; break;
            case '\n': output += "\\n"; break;
            case '\r': output += "\\r"; break;
            case '\t': output += "\\t"; break;
            default:
                if (c >= 0 && c < 32) {
                    char buf[7];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    output += buf;
                } else {
                    output += c;
                }
        }
    }
    
    return output;
}

// Helper function to generate a GUID
std::string generateGUID() {
    GUID guid;
    CoCreateGuid(&guid);
    
    char guidStr[39];
    sprintf_s(guidStr, sizeof(guidStr),
        "{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}",
        guid.Data1, guid.Data2, guid.Data3,
        guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3],
        guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7]);
    
    return std::string(guidStr);
}

// GetProviderModelsJson function - uses dynamic allocation instead of static buffer
// NOTE: Memory must be freed by caller using FreeString
const char* __stdcall GetProviderModelsJson(const char* providerInfoJson) {
    try {
        std::cout << "GetProviderModelsJson called with JSON: " << providerInfoJson << std::endl;
        
        // Parse the provider info JSON
        if (!providerInfoJson) {
            return createErrorResponse("Provider info JSON is null");
        }
        
        // Parse the JSON string
        std::string providerName;
        std::string apiKey;
        std::string apiEndpoint;
        std::string guid;
        
        try {
            // Simple parsing of the JSON string
            std::string jsonStr(providerInfoJson);
            
            // First, check for the "Provider" object
            size_t providerPos = jsonStr.find("\"Provider\":");
            if (providerPos == std::string::npos) {
                return createErrorResponse("Missing Provider object in JSON");
            }
            
            // Extract provider name
            size_t namePos = jsonStr.find("\"name\":");
            if (namePos != std::string::npos) {
                namePos = jsonStr.find("\"", namePos + 7); // Skip "name": and find the opening quote
                if (namePos != std::string::npos) {
                    size_t nameEndPos = jsonStr.find("\"", namePos + 1);
                    if (nameEndPos != std::string::npos) {
                        providerName = jsonStr.substr(namePos + 1, nameEndPos - namePos - 1);
                    }
                }
            }
            
            // Extract API key
            size_t keyPos = jsonStr.find("\"api_key\":");
            if (keyPos != std::string::npos) {
                keyPos = jsonStr.find("\"", keyPos + 10); // Skip "api_key": and find the opening quote
                if (keyPos != std::string::npos) {
                    size_t keyEndPos = jsonStr.find("\"", keyPos + 1);
                    if (keyEndPos != std::string::npos) {
                        apiKey = jsonStr.substr(keyPos + 1, keyEndPos - keyPos - 1);
                    }
                }
            }
            
            // Extract API endpoint
            size_t endpointPos = jsonStr.find("\"api_endpoint\":");
            if (endpointPos != std::string::npos) {
                endpointPos = jsonStr.find("\"", endpointPos + 15); // Skip "api_endpoint": and find the opening quote
                if (endpointPos != std::string::npos) {
                    size_t endpointEndPos = jsonStr.find("\"", endpointPos + 1);
                    if (endpointEndPos != std::string::npos) {
                        apiEndpoint = jsonStr.substr(endpointPos + 1, endpointEndPos - endpointPos - 1);
                    }
                }
            }
            
            // Extract GUID if present
            size_t guidPos = jsonStr.find("\"guid\":");
            if (guidPos != std::string::npos) {
                guidPos = jsonStr.find("\"", guidPos + 7); // Skip "guid": and find the opening quote
                if (guidPos != std::string::npos) {
                    size_t guidEndPos = jsonStr.find("\"", guidPos + 1);
                    if (guidEndPos != std::string::npos) {
                        guid = jsonStr.substr(guidPos + 1, guidEndPos - guidPos - 1);
                    }
                }
            }
        } catch (const std::exception& e) {
            std::string errorMsg = "Error parsing provider info JSON: ";
            errorMsg += e.what();
            return createErrorResponse(errorMsg);
        }
        
        // Check if we have the required fields
        if (providerName.empty()) {
            return createErrorResponse("Provider name is required");
        }
        
        std::cout << "Provider name: " << providerName << std::endl;
        std::cout << "API key length: " << apiKey.length() << std::endl;
        std::cout << "API endpoint: " << apiEndpoint << std::endl;
        std::cout << "GUID: " << guid << std::endl;
        
        // 1. Create the appropriate provider using the factory
        Provider* provider = ProviderFactory::createProvider(providerName);
        if (!provider) {
            return createErrorResponse("Unsupported provider type");
        }
        
        // 2. Set the provider info
        ProviderInfo providerInfo;
        providerInfo.name = providerName;
        providerInfo.apiKey = apiKey;
        providerInfo.apiEndpoint = apiEndpoint;
        providerInfo.guid = guid.empty() ? generateGUID() : guid; // Use provided GUID or generate a new one
        
        provider->setProviderInfo(providerInfo);
        
        // 3. Get the models from the provider
        std::vector<ModelInfo> models;
        try {
            // Get models from the provider
            models = provider->getModels();
            
            // Log whether we got models from the API or default models
            std::cout << "Retrieved " << models.size() << " models" << std::endl;
            std::cout << "First model name: " << (models.empty() ? "none" : models[0].name) << std::endl;
        } catch (const std::exception& e) {
            delete provider;
            std::string errorMsg = "Failed to get models: ";
            errorMsg += e.what();
            return createErrorResponse(errorMsg);
        }
        
        // 4. Convert models to JSON with minimal processing
        std::stringstream jsonStream;
        jsonStream << "{\"success\":true,\"models\":[";
        
        for (size_t i = 0; i < models.size(); ++i) {
            const auto& model = models[i];
            
            if (i > 0) {
                jsonStream << ",";
            }
            
            // Create a simplified JSON object with minimal escaping
            jsonStream << "{";
            jsonStream << "\"guid\":\"" << model.guid << "\",";
            jsonStream << "\"name\":\"" << model.name << "\",";
            // Remove description to simplify (often contains special chars)
            jsonStream << "\"description\":\"Model for " << model.name << "\",";
            jsonStream << "\"costPer1MTokens\":\"" << model.costPer1MTokens << "\",";
            jsonStream << "\"isAvailable\":\"" << model.isAvailable << "\"";
            jsonStream << "}";
        }
        
        jsonStream << "]}";
        
        // 5. Clean up
        delete provider;
        
        // 6. Allocate memory and return
        std::string jsonString = jsonStream.str();
        std::cout << "JSON string length: " << jsonString.length() << std::endl;
        
        // Allocate memory for the result and copy the JSON string
        return createContentResponse(jsonString);
    } catch (const std::exception& e) {
        std::string errorMsg = "Unexpected error: ";
        errorMsg += e.what();
        return createErrorResponse(errorMsg);
    }
}