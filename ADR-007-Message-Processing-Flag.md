# ADR 007: Message Processing Flag

## Status

Proposed

## Context

The ClarionChat DLL currently sends all messages in a conversation to the AI provider when the SendChatMessage function is called. There is no way to distinguish between messages that have been processed in previous interactions and new messages that need to be sent. Additionally, the position of new chat details is calculated based on the existing details, which can be inefficient and potentially error-prone. This can lead to confusion and potential inefficiencies.

When SendChatMessage is called with a chat header GUID, it retrieves all chat details associated with that header and sends them to the provider. It doesn't distinguish between previously processed messages and new ones. When a response is received, it's added as a new chat detail record with the next position number, but there's no flag to indicate which messages have been processed.

## Decision

We will make two enhancements to the ClarionChat DLL:

1. Add a "Processed" flag to the chat messages to help distinguish between messages that have been processed in previous interactions and new messages that need to be sent to the AI provider.

2. Add a "LastPosition" field to the chat headers to track the last position used in chat details, making it more efficient to determine the position for new messages.

Specifically, we will:

1. Add a `processed` field to the `ChatDetail` structure
2. Add a `lastPosition` field to the `ChatHeader` structure
3. Update the database schema to include a `Processed` column in the `aiChatDetail` table
4. Update the database schema to include a `LastPosition` column in the `aiChatHeader` table
5. Modify the `SendChatMessage` function to mark messages as processed after sending them
6. Add methods to update the processed status and last position

## Technical Implementation

### 1. Update the Structures

```cpp
// Update the ChatDetail Structure
struct ChatDetail {
    std::string guid;
    std::string headerGuid;
    int position;
    std::string role;
    std::string content;
    int processed;  // 0 = not processed, 1 = processed
};

// Update the ChatHeader Structure
struct ChatHeader {
    std::string guid;
    std::string description;
    std::string systemContent;
    std::string provider;
    std::string model;
    int lastPosition;  // Last position used in chat details
};
```

### 2. Update the Database Schema

```sql
-- Add Processed column to aiChatDetail table
ALTER TABLE aiChatDetail ADD COLUMN Processed INTEGER DEFAULT 0;

-- Update existing records to mark them as processed
UPDATE aiChatDetail SET Processed = 1;

-- Add LastPosition column to aiChatHeader table
ALTER TABLE aiChatHeader ADD COLUMN LastPosition INTEGER DEFAULT 0;

-- Update LastPosition based on the maximum position in aiChatDetail
UPDATE aiChatHeader SET LastPosition = (
    SELECT MAX(Position) FROM aiChatDetail
    WHERE aiChatDetail.aiChatHeaderGUID = aiChatHeader.GUID
);
```

### 3. Update the DatabaseManager Class for Processed Flag

Add a new method to update the processed status:

```cpp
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
```

### 4. Add Method to Update LastPosition

```cpp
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
```

### 5. Update the addChatDetail Method

```cpp
bool DatabaseManager::addChatDetail(const ChatDetail& detail) {
    // Existing code to add the chat detail...
    
    // Update the LastPosition in the header
    if (!updateChatHeaderLastPosition(detail.headerGuid.c_str(), detail.position)) {
        std::cerr << "Warning: Failed to update LastPosition in chat header" << std::endl;
        // Continue anyway, this is not critical
    } else {
        std::cout << "Updated LastPosition in chat header to " << detail.position << std::endl;
    }
    
    return true;
}
```

### 6. Update the SendChatMessage Function

Modify the function to mark messages as processed after sending them:

```cpp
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
```

### 7. Use LastPosition in SendChatMessage

```cpp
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
```

## Consequences

### Positive

- Clearer tracking of which messages have been processed
- Better debugging by logging which messages are new vs. previously processed
- More efficient position calculation using LastPosition
- Reduced risk of position calculation errors
- Foundation for future optimizations to only send unprocessed messages
- More explicit code that better reflects the intent and state of the system

### Negative

- Increased complexity in the codebase
- Additional database operations to update the processed status and last position
- Backward compatibility requires updating the database schema

## Next Steps

1. Apply the database schema update to existing installations
2. Rebuild and deploy the updated DLL
3. Consider future optimizations to only send unprocessed messages to the provider

In future versions, the `SendChatMessage` function could be optimized to only send unprocessed messages to the provider, rather than the entire conversation history. This would require changes to how the conversation context is maintained, but could improve efficiency, especially for long conversations.