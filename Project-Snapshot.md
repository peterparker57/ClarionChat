# ClarionChat DLL Project Snapshot

## Project Overview

The ClarionChat DLL is a C++ dynamic link library that interfaces with Clarion applications to provide AI functionality. The DLL connects to an SQLite database and makes API calls to various AI providers.

## Current State

As of March 22, 2025, we have successfully implemented the first version of the ClarionChat DLL with the following features:

1. **GetProviderModels Method**: Retrieves models from AI providers and stores them in the database.
   - Takes a provider GUID as input
   - Returns "success" or "fail: [reason]"

2. **Provider Factory Pattern**: Implemented a factory pattern to support multiple AI providers.
   - Currently supports Anthropic
   - Designed for easy addition of new providers

3. **Database Integration**: Connected to SQLite database for storing provider and model information.
   - Retrieves provider information
   - Deletes existing models
   - Adds new models

4. **Error Handling**: Implemented basic error handling with detailed error messages.

## Project Structure

The project follows a modular design with clear separation of concerns:

- **ClarionChat.h/cpp**: Main DLL interface with exported functions
- **DatabaseManager.h/cpp**: Database access layer
- **Provider.h**: Provider interface
- **ProviderFactory.h/cpp**: Factory for creating provider instances
- **AnthropicProvider.h/cpp**: Anthropic-specific implementation
- **Utils.h/cpp**: Utility functions (GUID generation, string manipulation)
- **sqlite3.h/c**: SQLite database engine
- **CMakeLists.txt**: Build configuration
- **build.bat**: Build script
- **main.cpp**: Test application entry point

## Database Schema

The DLL interacts with an SQLite database with the following tables:

### aiProviders Table
```sql
CREATE TABLE aiProviders (
  GUID CHAR(16) PRIMARY KEY,
  NAME CHAR(20),
  DESCRIPTION CHAR(300),
  API_KEY CHAR(200),
  API_ENDPOINT CHAR(200)
);
```

### aiModels Table
```sql
CREATE TABLE aiModels (
  GUID CHAR(16) PRIMARY KEY,
  PROVIDERGUID CHAR(16),
  NAME CHAR(20),
  DESCRIPTION CHAR(20),
  COST_PER_1M_TOKENS CHAR(10),
  IS_AVAILABLE CHAR(20)
);
```

## Build Process

The project uses CMake for building:

1. Configure with CMake: `cmake .. -A Win32`
2. Build with Visual Studio: `cmake --build . --config Release`
3. Output: `build\bin\Release\ClarionChat.dll`

## Clarion Integration

The DLL can be used in Clarion applications with the following module declaration:

```clarion
MODULE('ClarionChat.LIB')
  GetProviderModels(*CSTRING),CSTRING,RAW,PROC,PASCAL,NAME('GetProviderModels')
END
```

## Testing

The DLL has been tested with a Clarion application and is working correctly. The test application successfully:
1. Calls the GetProviderModels method
2. Passes a provider GUID
3. Receives a success or failure message

## Next Steps

See ADR-001-Next-Steps.md for detailed information about the planned next steps for the project.

## Technical Decisions

1. **Factory Pattern**: We chose to use a factory pattern for provider creation to make it easy to add support for new providers without modifying existing code.

2. **SQLite**: We chose SQLite for the database because it's lightweight, doesn't require a separate server, and is easy to integrate.

3. **Memory Management**: We use CoTaskMemAlloc for string returns to ensure proper memory management between C++ and Clarion.

4. **Error Handling**: We implemented a consistent error handling approach with detailed error messages to make troubleshooting easier.

## Known Issues and Limitations

1. **Limited Provider Support**: Currently only supports Anthropic.

2. **Simplified API Calls**: The current implementation uses dummy data instead of making actual API calls.

3. **Limited Functionality**: Only implements the GetProviderModels method.

4. **Fixed Database Path**: The database path is hardcoded in the DLL.

## Dependencies

1. **SQLite**: For database access
2. **Windows API**: For memory management (CoTaskMemAlloc)

## Contributors

- Project Team

## License

This project is licensed under the MIT License.