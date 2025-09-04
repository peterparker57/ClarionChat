# ADR 011: Memory Management for DLL Functions

## Status

Accepted

## Context

The ClarionChat DLL exports several functions that return dynamically allocated strings to the caller. These functions include:

- `GetProviderModels`
- `SendChatMessage`
- `GetProviderModelsJson`
- `SendChatMessageJson`

In the previous implementation, these functions used `CoTaskMemAlloc` to allocate memory, but there was no corresponding function for the caller to free this memory. This could lead to memory leaks when the DLL is used from Clarion or other applications.

Additionally, different functions used different memory allocation methods:
- Some used `CoTaskMemAlloc`
- `GetProviderModelsJson` used a static buffer

This inconsistency made it difficult to properly manage memory and could lead to issues when the DLL is used in different contexts.

## Decision

We will make the following improvements to the memory management in the ClarionChat DLL:

1. Add a `FreeString` function that allows callers to free memory allocated by the DLL
2. Use `malloc` consistently for all string allocations in exported functions
3. Update all helper functions to use `malloc` instead of `CoTaskMemAlloc`
4. Replace the static buffer in `GetProviderModelsJson` with dynamic allocation
5. Add clear documentation about memory management requirements

Specifically, we will:

1. Add a `FreeString` function to ClarionChat.h:
```c
DLL_EXPORT void __stdcall FreeString(char* str) {
    if (str) {
        free(str);
    }
}
```

2. Update all helper functions to use `malloc` instead of `CoTaskMemAlloc`
3. Update `GetProviderModelsJson` to use dynamic allocation instead of a static buffer
4. Add comments to all exported functions indicating that the caller must free the returned string using `FreeString`

## Technical Implementation

### 1. Add FreeString Function

```cpp
// Implementation of FreeString function to free memory allocated by DLL functions
DLL_EXPORT void __stdcall FreeString(char* str) {
    if (str) {
        free(str);
    }
}
```

### 2. Update Helper Functions

```cpp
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
    // ...
    char* result = (char*)malloc(len);
    // ...
}

// Helper function to create a response with content
// NOTE: Memory must be freed by caller using FreeString
const char* createContentResponse(const std::string& content) {
    // ...
    char* result = (char*)malloc(len);
    // ...
}
```

### 3. Update GetProviderModelsJson

Replace the static buffer with dynamic allocation:

```cpp
// GetProviderModelsJson function - uses dynamic allocation instead of static buffer
// NOTE: Memory must be freed by caller using FreeString
const char* __stdcall GetProviderModelsJson(const char* providerInfoJson) {
    // ...
    return createContentResponse(jsonString);
}
```

## Consequences

### Positive

- Clearer memory management with explicit ownership transfer
- Consistent allocation method across all functions
- Reduced risk of memory leaks
- Better documentation of memory management requirements
- Improved maintainability and reliability

### Negative

- Backward compatibility requires callers to update their code to call `FreeString`
- Slightly increased complexity for callers who must remember to free memory
- Potential for memory leaks if callers forget to call `FreeString`

## Next Steps

1. Update all tests to use `FreeString` to free memory
2. Add a new test specifically for memory management (`test_free_string.cpp`)
3. Update documentation to emphasize the need to call `FreeString`
4. Consider adding memory leak detection to the test suite

## Usage Example

```cpp
// Example of proper memory management when using the DLL
const char* response = SendChatMessage(chatHeaderGuid);
if (response) {
    // Use the response...
    printf("Response: %s\n", response);
    
    // Free the memory when done
    FreeString((char*)response);
}