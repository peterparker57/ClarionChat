# ClarionChat Project Snapshot - March 22, 2025

## Project Overview
ClarionChat is a C++ DLL that interfaces with a Clarion application to provide AI functionality. The DLL connects to an SQLite database and makes API calls to various AI providers (Anthropic, OpenAI, Ollama). It supports retrieving models from providers and sending messages to AI models.

## Recent Changes
The most recent updates focused on:

1. Improving the model retrieval functionality for all three AI providers (Anthropic, OpenAI, and Ollama) in the ClarionChat DLL. The changes ensure that each provider can correctly retrieve and parse the list of available models from their respective APIs.

2. Adding an automatic headline generation feature that creates descriptive headlines for chat conversations and updates the ChatHeader description with these headlines.

3. Optimizing the Ollama provider to improve performance and reduce system slowdowns when interacting with local Ollama models. The changes address issues with response time and system resource usage.

4. Fixing the OpenAI provider to work correctly with O1/O3 models, which have different API parameter requirements compared to the standard GPT models. The changes ensure proper parameter handling, improved error reporting, and better content extraction.

### Key Changes - Model Retrieval
- Added `createDefaultModels()` function to each provider class to encapsulate the default model creation logic
- Implemented robust JSON response parsing for all providers
- Added detailed debug output to help diagnose issues
- Improved error handling to ensure graceful fallback to default models when needed

### Key Changes - Headline Generation
- Added a new method `updateChatHeaderDescription` to the DatabaseManager class to update the Description field in the aiChatHeader table
- Modified the SendChatMessage function to send a second request to generate a headline after receiving a response
- Implemented a system that uses the original user message and AI response to create a concise headline
- Added logic to limit headlines to 50 characters and update the ChatHeader description
- Ensured that headline generation failures don't affect the original response

### Key Changes - Ollama Optimizations
- Added performance parameters to the API requests to reduce generation time and resource usage
- Improved error handling in the response parsing code
- Added more detailed logging to help diagnose issues
- Optimized headline generation for Ollama models with shorter prompts and reduced token count
- Implemented provider-specific optimizations to handle the different characteristics of local models

### Key Changes - OpenAI Provider Fixes
- Added model-specific parameter handling to use the correct parameters for different model types
- For O1/O3 models, removed unsupported parameters and used the correct alternatives
- Improved error handling with detailed logging and response body parsing
- Updated the content extraction method to handle escaped quotes within responses
- Added try-catch blocks to prevent crashes during content extraction

### Provider-Specific Improvements
- **Anthropic Provider**: Fixed JSON parsing to correctly extract model information from the Anthropic API response. Successfully retrieves 9 models from the Anthropic API.
- **OpenAI Provider**: Implemented robust string-based parsing to extract model IDs from the OpenAI API response. Successfully retrieves 49 models from the OpenAI API.
- **Ollama Provider**: Fixed JSON parsing to correctly extract model information from the Ollama API response. Successfully retrieves 12 models from the Ollama API.

## Project Structure
The project consists of the following key files:

### Core Files
- `ClarionChat.h/cpp`: Main DLL interface and exported functions
- `Provider.h`: Base interface for AI providers
- `ProviderFactory.h/cpp`: Factory for creating provider instances
- `DatabaseManager.h/cpp`: Handles database operations
- `HttpUtils.h/cpp`: Utilities for making HTTP requests
- `Utils.h/cpp`: General utility functions
- `JSON.h`: JSON parsing utilities

### Provider Implementations
- `AnthropicProvider.h/cpp`: Implementation for Anthropic API
- `OpenAIProvider.h/cpp`: Implementation for OpenAI API
- `OllamaProvider.h/cpp`: Implementation for Ollama API

### Testing
- `main.cpp`: Test application for the DLL
- `test_db.cpp`: Database testing utilities

### External Dependencies
- `sqlite3.h/c`: SQLite database library
- `third_party/nlohmann/json.hpp`: JSON parsing library

## Build System
The project uses CMake for building. The build process creates:
- `ClarionChat.dll`: The main DLL for use in Clarion applications
- `ClarionChatTest.exe`: A test application for testing the DLL functionality

## Testing
All providers were tested using the ClarionChatTest.exe application with the following provider GUIDs:
- Anthropic: VY2M7PTLUKE3E7W5
- OpenAI: TPZ2NIO8A4J599VA
- Ollama: 81RARJ1HID43Q75Z

## Next Steps
- Add support for streaming responses
- Implement better error handling for API rate limits and other common issues
- Add more comprehensive testing
- Improve documentation
- Consider adding an option to disable headline generation for certain chat types
- Explore ways to make the headline generation more efficient
- Add support for customizing the headline generation prompt
- Implement a timeout mechanism for Ollama API calls
- Add a configuration option to disable headline generation for Ollama models if performance is still an issue
- Explore alternative approaches for local model integration that reduce system resource usage
- Add a configuration option to specify model-specific parameters for different API providers
- Implement better handling for different model families as providers add new models
- Create a more robust parameter validation system to catch API compatibility issues early

## Database Schema
The project uses an SQLite database with the following tables:
- Providers: Stores information about AI providers
- Models: Stores information about AI models
- ChatHeaders: Stores information about chat sessions
- ChatDetails: Stores individual messages in chat sessions

## API Keys
The project requires API keys for the following services:
- Anthropic API
- OpenAI API
- Ollama API (local installation)

## Notes
- The DLL is designed to be used with Clarion applications
- The project is still under active development
- The code includes extensive error handling and logging for debugging purposes
