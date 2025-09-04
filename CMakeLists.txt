cmake_minimum_required(VERSION 3.10)
project(ClarionChat)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Set platform to Win32 (required for Clarion compatibility)
set(CMAKE_GENERATOR "Visual Studio 17 2022")
set(CMAKE_GENERATOR_TOOLSET "host=x64")
set(CMAKE_GENERATOR_PLATFORM "Win32")

# Add source files
set(SOURCES
    ClarionChat.cpp
    DatabaseManager.cpp
    AnthropicProvider.cpp
    OpenAIProvider.cpp
    OllamaProvider.cpp
    GeminiProvider.cpp
    DeepSeekProvider.cpp
    ProviderFactory.cpp
    Utils.cpp
    HttpUtils.cpp
    SendChatMessageJson.cpp
    sqlite3.c
)

# Add header files
set(HEADERS
    ClarionChat.h
    DatabaseManager.h
    Provider.h
    AnthropicProvider.h
    OpenAIProvider.h
    OllamaProvider.h
    GeminiProvider.h
    DeepSeekProvider.h
    ProviderFactory.h
    Utils.h
    HttpUtils.h
    sqlite3.h
)

# Create the DLL
add_library(ClarionChat SHARED ${SOURCES} ${HEADERS} ClarionChat.def)

# Set the output name
set_target_properties(ClarionChat PROPERTIES OUTPUT_NAME "ClarionChat")

# Include directories
target_include_directories(ClarionChat PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

# Set the module definition file
if(MSVC)
    set_target_properties(ClarionChat PROPERTIES LINK_FLAGS "/DEF:\"${CMAKE_CURRENT_SOURCE_DIR}/ClarionChat.def\"")
endif()

# Set the platform to Win32
if(MSVC)
    set_target_properties(ClarionChat PROPERTIES COMPILE_FLAGS "/DWIN32")
    set_target_properties(ClarionChat PROPERTIES LINK_FLAGS_RELEASE "/MACHINE:X86")
    set_target_properties(ClarionChat PROPERTIES LINK_FLAGS_DEBUG "/MACHINE:X86")
endif()

# Add preprocessor definitions
target_compile_definitions(ClarionChat PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

# Link with required libraries
target_link_libraries(ClarionChat PRIVATE
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for the new providers
add_executable(TestNewProviders test_new_providers.cpp)
target_include_directories(TestNewProviders PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestNewProviders PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestNewProviders PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for the provider models JSON function
add_executable(TestProviderModelsJson test_provider_models_json.cpp)
target_include_directories(TestProviderModelsJson PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestProviderModelsJson PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestProviderModelsJson PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for sending messages
add_executable(TestSendMessage test_send_message.cpp)
target_include_directories(TestSendMessage PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestSendMessage PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestSendMessage PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing with Ollama
add_executable(TestOllamaJson test_ollama_json.cpp)
target_include_directories(TestOllamaJson PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestOllamaJson PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestOllamaJson PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing error handling
add_executable(TestAnthropicError test_anthropic_error.cpp)
target_include_directories(TestAnthropicError PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestAnthropicError PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestAnthropicError PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing with Anthropic (sausage query)
add_executable(TestAnthropicSausage test_anthropic_sausage.cpp)
target_include_directories(TestAnthropicSausage PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestAnthropicSausage PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestAnthropicSausage PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing with Anthropic
add_executable(TestAnthropicJson test_anthropic_json.cpp)
target_include_directories(TestAnthropicJson PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestAnthropicJson PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestAnthropicJson PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for sending chat messages with JSON
add_executable(TestSendChatMessageJson test_send_chat_message_json.cpp)
target_include_directories(TestSendChatMessageJson PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestSendChatMessageJson PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestSendChatMessageJson PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing the processed flag
add_executable(TestProcessedFlag test_processed_flag.cpp DatabaseManager.cpp Utils.cpp sqlite3.c ClarionChat.cpp ProviderFactory.cpp AnthropicProvider.cpp OpenAIProvider.cpp OllamaProvider.cpp GeminiProvider.cpp DeepSeekProvider.cpp HttpUtils.cpp)
target_include_directories(TestProcessedFlag PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestProcessedFlag PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestProcessedFlag PRIVATE
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a test executable for testing the FreeString memory management
add_executable(TestFreeString test_free_string.cpp)
target_include_directories(TestFreeString PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_compile_definitions(TestFreeString PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
target_link_libraries(TestFreeString PRIVATE
    ClarionChat
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Create a simple test executable
add_executable(ClarionChatTest main.cpp ClarionChat.cpp DatabaseManager.cpp AnthropicProvider.cpp OpenAIProvider.cpp OllamaProvider.cpp GeminiProvider.cpp DeepSeekProvider.cpp ProviderFactory.cpp Utils.cpp HttpUtils.cpp sqlite3.c)
target_include_directories(ClarionChatTest PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)
target_include_directories(ClarionChatTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(ClarionChatTest PRIVATE
    _CRT_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    CLARION_CHAT_TEST
)

# Link test executable with required libraries
target_link_libraries(ClarionChatTest PRIVATE
    ole32  # For CoTaskMemAlloc
    winhttp  # For HTTP requests
)

# Add a custom command to copy the DLL to the output directory
add_custom_command(TARGET ClarionChat POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:ClarionChat>
        ${CMAKE_BINARY_DIR}/bin/$<CONFIG>/ClarionChat.dll
)