#include "DatabaseManager.h"
#include "Utils.h"
#include <iostream>

DatabaseManager::DatabaseManager() : db(nullptr) {}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect(const char* dbPath) {
    // Check if the file exists before trying to open it
    FILE* file = nullptr;
    fopen_s(&file, dbPath, "r");
    if (!file) {
        std::string errorMsg = "Database file does not exist at the specified path: ";
        errorMsg += dbPath;
        std::cerr << errorMsg << std::endl;
        db = nullptr;
        return false;
    }
    fclose(file);
    
    // Now try to open the database with shared cache mode
    int rc = sqlite3_open_v2(dbPath, &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_SHAREDCACHE, NULL);
    if (rc != SQLITE_OK) {
        // Get detailed SQLite error information
        std::string sqliteError = sqlite3_errmsg(db);
        int extendedErrorCode = sqlite3_extended_errcode(db);
        
        std::string errorMsg = "Error opening database: ";
        errorMsg += sqliteError;
        errorMsg += " (SQLite Error Code: ";
        errorMsg += std::to_string(extendedErrorCode);
        errorMsg += ", Path: ";
        errorMsg += dbPath;
        errorMsg += ")";
        
        std::cerr << errorMsg << std::endl;
        
        // Additional diagnostic information
        std::cerr << "Database file exists but could not be opened. Check permissions or file integrity." << std::endl;
        std::cerr << "SQLite extended error code: " << extendedErrorCode << std::endl;
        std::cerr << "SQLite error message: " << sqliteError << std::endl;
        
        sqlite3_close(db);
        db = nullptr;
        return false;
    }
    
    // Verify that the database has the required tables
    sqlite3_stmt* stmt;
    std::string sql = "SELECT name FROM sqlite_master WHERE type='table' AND name='aiProviders'";
    rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK || sqlite3_step(stmt) != SQLITE_ROW) {
        std::string errorMsg = "Database file exists but does not contain the required tables. ";
        errorMsg += "This may not be a valid ClarionChat database or the schema needs to be updated. ";
        errorMsg += "(Path: ";
        errorMsg += dbPath;
        errorMsg += ")";
        std::cerr << errorMsg << std::endl;
        
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        db = nullptr;
        return false;
    }
    
    sqlite3_finalize(stmt);
    return true;
}

bool DatabaseManager::disconnect() {
    if (db) {
        int rc = sqlite3_close(db);
        if (rc != SQLITE_OK) {
            std::cerr << "Error closing database: " << sqlite3_errmsg(db) << std::endl;
            return false;
        }
        db = nullptr;
    }
    return true;
}

ProviderInfo DatabaseManager::getProviderByGUID(const char* guid) {
    ProviderInfo info;
    
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return info;
    }
    
    std::string sql = "SELECT GUID, NAME, DESCRIPTION, API_KEY, API_ENDPOINT FROM aiProviders WHERE GUID = ?";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return info;
    }
    
    sqlite3_bind_text(stmt, 1, guid, -1, SQLITE_STATIC);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        info.guid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        info.name = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        info.description = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        info.apiKey = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        info.apiEndpoint = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
    }
    
    sqlite3_finalize(stmt);
    return info;
}

ProviderInfo DatabaseManager::getProviderByName(const char* name) {
    ProviderInfo info;
    
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return info;
    }
    
    // Use LIKE with trimmed name to handle trailing spaces
    std::string sql = "SELECT GUID, NAME, DESCRIPTION, API_KEY, API_ENDPOINT FROM aiProviders WHERE trim(NAME) = trim(?)";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return info;
    }
    
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        info.guid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        info.name = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        info.description = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        info.apiKey = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        info.apiEndpoint = Utils::trimString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
    }
    
    sqlite3_finalize(stmt);
    return info;
}

bool DatabaseManager::deleteModelsByProviderGUID(const char* providerGuid) {
    if (!db) {
        std::string errorMsg = "Database not connected when trying to delete models for provider: ";
        errorMsg += providerGuid;
        std::cerr << errorMsg << std::endl;
        throw std::runtime_error(errorMsg);
    }
    
    // First check if the aiModels table exists
    sqlite3_stmt* checkStmt;
    std::string checkSql = "SELECT name FROM sqlite_master WHERE type='table' AND name='aiModels'";
    int rc = sqlite3_prepare_v2(db, checkSql.c_str(), -1, &checkStmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::string errorMsg = "Error checking if aiModels table exists: ";
        errorMsg += sqlite3_errmsg(db);
        std::cerr << errorMsg << std::endl;
        throw std::runtime_error(errorMsg);
    }
    
    bool tableExists = (sqlite3_step(checkStmt) == SQLITE_ROW);
    sqlite3_finalize(checkStmt);
    
    if (!tableExists) {
        std::string errorMsg = "Table 'aiModels' does not exist in the database! ";
        errorMsg += "Database may be corrupted or not properly initialized. ";
        errorMsg += "Provider GUID: ";
        errorMsg += providerGuid;
        std::cerr << errorMsg << std::endl;
        throw std::runtime_error(errorMsg);
    }
    
    // Now proceed with the delete operation
    std::string sql = "DELETE FROM aiModels WHERE PROVIDERGUID = ?";
    
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::string errorMsg = "Error preparing statement to delete models: ";
        errorMsg += sqlite3_errmsg(db);
        errorMsg += " (Provider GUID: ";
        errorMsg += providerGuid;
        errorMsg += ")";
        std::cerr << errorMsg << std::endl;
        throw std::runtime_error(errorMsg);
    }
    
    sqlite3_bind_text(stmt, 1, providerGuid, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        // Get detailed SQLite error information
        std::string sqliteError = sqlite3_errmsg(db);
        int extendedErrorCode = sqlite3_extended_errcode(db);
        
        std::string errorMsg = "Error deleting models: ";
        errorMsg += sqliteError;
        errorMsg += " (SQLite Error Code: ";
        errorMsg += std::to_string(extendedErrorCode);
        errorMsg += ", Provider GUID: ";
        errorMsg += providerGuid;
        errorMsg += ")";
        std::cerr << errorMsg << std::endl;
        
        // Log additional diagnostic information
        std::cerr << "SQLite extended error code: " << extendedErrorCode << std::endl;
        std::cerr << "SQLite error message: " << sqliteError << std::endl;
        
        // Check for specific error conditions
        if (extendedErrorCode == SQLITE_READONLY) {
            std::cerr << "Database is opened in read-only mode. Cannot delete records." << std::endl;
            throw std::runtime_error(errorMsg + " Database is in read-only mode.");
        } else if (extendedErrorCode == SQLITE_BUSY || extendedErrorCode == SQLITE_LOCKED) {
            std::cerr << "Database is locked by another process. Try again later." << std::endl;
            throw std::runtime_error(errorMsg + " Database is locked by another process.");
        } else {
            throw std::runtime_error(errorMsg);
        }
    }
    
    return true;
}

bool DatabaseManager::addModel(const ModelInfo& model) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "INSERT INTO aiModels (GUID, PROVIDERGUID, NAME, DESCRIPTION, COST_PER_1M_TOKENS, IS_AVAILABLE) VALUES (?, ?, ?, ?, ?, ?)";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, model.guid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, model.providerGuid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, model.name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, model.description.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, model.costPer1MTokens.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 6, model.isAvailable.c_str(), -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error adding model: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return true;
}

ChatHeader DatabaseManager::getChatHeaderByGUID(const char* guid) {
    ChatHeader header;
    
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return header;
    }
    
    std::string sql = "SELECT GUID, Description, SystemContent, Provider, Model, LastPosition FROM aiChatHeader WHERE GUID = ?";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return header;
    }
    
    sqlite3_bind_text(stmt, 1, guid, -1, SQLITE_STATIC);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        header.guid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        header.description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        header.systemContent = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        header.provider = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        header.model = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        header.lastPosition = sqlite3_column_int(stmt, 5);
    }
    
    sqlite3_finalize(stmt);
    return header;
}

std::vector<ChatDetail> DatabaseManager::getChatDetailsByHeaderGUID(const char* headerGuid) {
    std::vector<ChatDetail> details;
    
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return details;
    }
    
    std::string sql = "SELECT GUID, aiChatHeaderGUID, Position, Role, Content, Processed FROM aiChatDetail WHERE aiChatHeaderGUID = ? ORDER BY Position";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return details;
    }
    
    sqlite3_bind_text(stmt, 1, headerGuid, -1, SQLITE_STATIC);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ChatDetail detail;
        detail.guid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        detail.headerGuid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        detail.position = sqlite3_column_int(stmt, 2);
        detail.role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        detail.content = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        detail.processed = sqlite3_column_int(stmt, 5);
        
        details.push_back(detail);
    }
    
    sqlite3_finalize(stmt);
    return details;
}

bool DatabaseManager::addChatDetail(const ChatDetail& detail) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "INSERT INTO aiChatDetail (GUID, aiChatHeaderGUID, Position, Role, Content, Processed) VALUES (?, ?, ?, ?, ?, ?)";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, detail.guid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, detail.headerGuid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, detail.position);
    sqlite3_bind_text(stmt, 4, detail.role.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, detail.content.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 6, detail.processed);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error adding chat detail: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    // Update the LastPosition in the header
    if (!updateChatHeaderLastPosition(detail.headerGuid.c_str(), detail.position)) {
        std::cerr << "Warning: Failed to update LastPosition in chat header" << std::endl;
        // Continue anyway, this is not critical
    } else {
        std::cout << "Updated LastPosition in chat header to " << detail.position << std::endl;
    }
    
    return true;
}

bool DatabaseManager::updateChatHeaderDescription(const char* headerGuid, const std::string& description) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "UPDATE aiChatHeader SET Description = ? WHERE GUID = ?";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, description.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, headerGuid, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error updating chat header description: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return true;
}

bool DatabaseManager::updateChatDetailProcessed(const char* detailGuid, int processed) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "UPDATE aiChatDetail SET Processed = ? WHERE GUID = ?";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, processed);
    sqlite3_bind_text(stmt, 2, detailGuid, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error updating chat detail processed status: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return true;
}

bool DatabaseManager::updateChatHeaderLastPosition(const char* headerGuid, int lastPosition) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "UPDATE aiChatHeader SET LastPosition = ? WHERE GUID = ?";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, lastPosition);
    sqlite3_bind_text(stmt, 2, headerGuid, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error updating chat header last position: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return true;
}

bool DatabaseManager::addUsageInfo(const UsageInfo& usage) {
    if (!db) {
        std::cerr << "Database not connected" << std::endl;
        return false;
    }
    
    std::string sql = "INSERT INTO aiUsage (GUID, ChatDetailGUID, ProviderName, ModelName, PromptTokens, CompletionTokens, TotalTokens, Cost) VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Error preparing statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, usage.guid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, usage.chatDetailGuid.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, usage.providerName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, usage.modelName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 5, usage.promptTokens);
    sqlite3_bind_int(stmt, 6, usage.completionTokens);
    sqlite3_bind_int(stmt, 7, usage.totalTokens);
    sqlite3_bind_double(stmt, 8, usage.cost);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Error adding usage info: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return true;
}