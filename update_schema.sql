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

-- Display the updated schemas
PRAGMA table_info(aiChatDetail);
PRAGMA table_info(aiChatHeader);