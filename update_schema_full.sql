-- ClarionChat Database Schema Update Script

-- 1. Add Processed column to aiChatDetail table
ALTER TABLE aiChatDetail ADD COLUMN Processed INTEGER DEFAULT 0;

-- 2. Update existing records to mark them as processed
UPDATE aiChatDetail SET Processed = 1;

-- 3. Add LastPosition column to aiChatHeader table
ALTER TABLE aiChatHeader ADD COLUMN LastPosition INTEGER DEFAULT 0;

-- 4. Update LastPosition based on the maximum position in aiChatDetail
UPDATE aiChatHeader SET LastPosition = (
    SELECT MAX(Position) FROM aiChatDetail 
    WHERE aiChatDetail.aiChatHeaderGUID = aiChatHeader.GUID
);

-- 5. Rename ProviderGUID column to ProviderName in aiUsage table
-- Note: SQLite doesn't support direct column renaming, so we need to create a new table
CREATE TABLE aiUsage_new (
    GUID TEXT PRIMARY KEY,
    ChatDetailGUID TEXT,
    ProviderName TEXT,
    ModelName TEXT,
    PromptTokens INTEGER,
    CompletionTokens INTEGER,
    TotalTokens INTEGER,
    Cost REAL,
    Timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (ChatDetailGUID) REFERENCES aiChatDetail(GUID)
);

-- 6. Copy data from old table to new table
INSERT INTO aiUsage_new
SELECT 
    GUID,
    ChatDetailGUID,
    (SELECT NAME FROM aiProviders WHERE GUID = ProviderGUID) AS ProviderName,
    ModelName,
    PromptTokens,
    CompletionTokens,
    TotalTokens,
    Cost,
    Timestamp
FROM aiUsage;

-- 7. Drop old table and rename new table
DROP TABLE aiUsage;
ALTER TABLE aiUsage_new RENAME TO aiUsage;

-- 8. Display the updated schemas
PRAGMA table_info(aiChatDetail);
PRAGMA table_info(aiChatHeader);
PRAGMA table_info(aiUsage);