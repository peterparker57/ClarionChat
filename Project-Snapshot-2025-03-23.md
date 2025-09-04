# ClarionChat Project Snapshot - March 23, 2025

## Overview

ClarionChat is a DLL that provides AI chat capabilities to Clarion applications. It connects to various AI providers (OpenAI, Anthropic, Ollama, Gemini, DeepSeek) and provides a simple interface for sending messages and receiving responses.

## Recent Changes

### 1. Provider Name References

Changed from using GUIDs to using provider names directly in the following areas:
- The `aiChatHeader` table now stores the provider name instead of the provider GUID
- The `aiUsage` table now has a `ProviderName` column instead of `ProviderGUID`
- Added a `getProviderByName` method to the `DatabaseManager` class
- Updated the `SendChatMessage` function to use the provider name directly

### 2. Message Processing

Added a `Processed` flag to chat messages to track which messages have been processed:
- Added a `processed` field to the `ChatDetail` structure
- Added a `Processed` column to the `aiChatDetail` table
- Modified the `SendChatMessage` function to mark messages as processed

### 3. Position Tracking

Added a `LastPosition` field to chat headers for more efficient position tracking:
- Added a `lastPosition` field to the `ChatHeader` structure
- Added a `LastPosition` column to the `aiChatHeader` table
- Modified the `SendChatMessage` function to use the `LastPosition` field

### 4. Build Process

Established a standard build process to ensure the DLL is built as 32-bit for Clarion compatibility:
- Updated the CMakeLists.txt file with the correct settings
- Added machine architecture flags to the build process
- Created documentation for verifying the DLL architecture

## Project Structure

### Core Files

- **ClarionChat.cpp/h**: Main DLL interface with exported functions
- **DatabaseManager.cpp/h**: Database access layer for SQLite
- **Provider.h**: Abstract base class for AI providers
- **ProviderFactory.cpp/h**: Factory for creating provider instances
- **AnthropicProvider.cpp/h**: Implementation for Anthropic Claude
- **OpenAIProvider.cpp/h**: Implementation for OpenAI GPT models
- **OllamaProvider.cpp/h**: Implementation for Ollama local models
- **GeminiProvider.cpp/h**: Implementation for Google Gemini models
- **DeepSeekProvider.cpp/h**: Implementation for DeepSeek models
- **HttpUtils.cpp/h**: HTTP utilities for API requests
- **Utils.cpp/h**: General utility functions
- **JSON.h**: JSON parsing utilities (nlohmann/json)
- **sqlite3.c/h**: SQLite database engine

### Test Files

- **main.cpp**: Simple test application
- **test_db.cpp**: Database testing
- **test_new_providers.cpp**: Tests for new AI providers
- **test_send_message.cpp**: Tests for sending messages
- **test_processed_flag.cpp**: Tests for the processed flag implementation

### Documentation

- **README.md**: Main project documentation
- **README_UPDATES.md**: Instructions for applying updates
- **update_schema_full.sql**: SQL script for database schema updates
- **ADR-007-Message-Processing-Flag.md**: ADR for message processing flag
- **ADR-008-Provider-Name-References.md**: ADR for provider name references
- **ADR-009-Database-Schema-Enhancements.md**: ADR for database schema changes
- **ADR-010-Future-Enhancements.md**: ADR for future enhancements

## Build Instructions

To build the ClarionChat DLL, follow these steps:

1. Open a PowerShell terminal
2. Navigate to the project directory
3. Create a build directory and run CMake:

```powershell
cd h:/Dev/AIProjects/ClarionChat
if (Test-Path -Path "build") { Remove-Item -Recurse -Force build }
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A Win32 ..
cmake --build . --config Release
```

## Verifying the DLL

To verify that the DLL is built as 32-bit (required for Clarion compatibility), you can use the following PowerShell script:

```powershell
$dllPath = "H:/Dev/AIProjects/ClarionChat/build/bin/Release/ClarionChat.dll"
if (Test-Path $dllPath) {
    $bytes = [System.IO.File]::ReadAllBytes($dllPath)
    $peOffset = [BitConverter]::ToInt32($bytes, 0x3C)
    $machineType = [BitConverter]::ToUInt16($bytes, $peOffset + 4)
    if ($machineType -eq 0x014c) {
        "32-bit DLL (x86)"
    } elseif ($machineType -eq 0x8664) {
        "64-bit DLL (x64)"
    } else {
        "Unknown architecture: $machineType"
    }
} else {
    "DLL not found at $dllPath"
}
```

## Database Schema

The ClarionChat DLL uses an SQLite database with the following tables:

- **aiProviders**: Stores information about AI providers
- **aiModels**: Stores information about AI models
- **aiChatHeader**: Stores chat header information
- **aiChatDetail**: Stores individual chat messages
- **aiUsage**: Stores usage information for billing purposes

Recent schema changes include:
- Added `Processed` column to `aiChatDetail`
- Added `LastPosition` column to `aiChatHeader`
- Changed `ProviderGUID` to `ProviderName` in `aiUsage`

## Future Enhancements

Planned future enhancements include:

1. **Optimized Message Sending**: Only send unprocessed messages to the provider
2. **Provider Configuration UI**: Develop a UI for configuring providers
3. **Message Streaming**: Implement streaming responses from AI providers
4. **Conversation Management**: Add features for managing conversations
5. **Error Handling Improvements**: Enhance error handling with more detailed error messages
6. **Performance Optimizations**: Identify and optimize performance bottlenecks
7. **Security Enhancements**: Implement encryption for sensitive data
8. **Database Optimizations**: Improve database performance and reliability

See ADR-010 for more details on these planned enhancements.

## Current Status

The project is currently stable and ready for use. All tests are passing, and the DLL is correctly built as 32-bit for Clarion compatibility. The recent changes to provider references, message processing, and position tracking have improved the code's readability, efficiency, and maintainability.