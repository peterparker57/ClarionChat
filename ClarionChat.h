#pragma once

#include <string>

// Helper function declarations
const char* createSuccessResponse();
const char* createErrorResponse(const std::string& errorMessage);
const char* createContentResponse(const std::string& content);

#define DLL_EXPORT __declspec(dllexport)

extern "C" {
    /**
     * Frees memory allocated by DLL functions
     * @param str Pointer to string to free
     */
    DLL_EXPORT void __stdcall FreeString(char* str);
    /**
     * Gets the models for a specific provider.
     *
     * @param providerGuid The GUID of the provider
     * @return A string containing "success" or "fail: [reason]"
     */
    __declspec(dllexport) const char* __stdcall GetProviderModels(const char* providerGuid);
    
    /**
     * Gets the models for a specific provider and returns them as a JSON string.
     * This function does not access the SQLite database.
     *
     * @param providerInfoJson A JSON string containing the provider information:
     *        {
     *          "Provider": {
     *            "name": "Provider name (e.g., OpenAI, Anthropic, Ollama)",
     *            "api_key": "API key for the provider",
     *            "api_endpoint": "API endpoint for the provider (optional)",
     *            "guid": "Provider GUID (optional)"
     *          }
     *        }
     * @return A JSON string containing the models or "fail: [reason]" if an error occurred
     */
    __declspec(dllexport) const char* __stdcall GetProviderModelsJson(const char* providerInfoJson);
    
    /**
     * Sends a chat message to a specific provider using JSON input and output.
     * This function does not access the SQLite database.
     *
     * @param chatInfoJson A JSON string containing the provider information, chat header, and chat detail:
     *        {
     *          "Provider": {
     *            "name": "Provider name (e.g., OpenAI, Anthropic, Ollama)",
     *            "api_key": "API key for the provider",
     *            "api_endpoint": "API endpoint for the provider (optional)"
     *          },
     *          "aiChatHeader": {
     *            "Description": "Chat session description",
     *            "SystemContent": "System message content",
     *            "Provider": "Provider name",
     *            "Model": "Model name",
     *            "LastPosition": 3
     *          },
     *          "aiChatDetail": [
     *            {
     *              "Position": 1,
     *              "Role": "user",
     *              "Content": "User message",
     *              "Processed": true
     *            },
     *            ...
     *          ]
     *        }
     * @return A JSON string containing the assistant's response:
     *        {
     *          "Result": "Success",
     *          "Error": "",
     *          "Role": "assistant",
     *          "Content": "Assistant's response",
     *          "Subject": "A brief subject line extracted from the response"
     *        }
     *        or in case of error:
     *        {
     *          "Result": "Fail",
     *          "Error": "Error message",
     *          "Role": "assistant",
     *          "Content": "Error: Error message",
     *          "Subject": "Error"
     *        }
     */
    __declspec(dllexport) const char* __stdcall SendChatMessageJson(const char* chatInfoJson);
    
    /**
     * Sends a message to the AI provider and returns the response.
     *
     * @param chatHeaderGuid The GUID of the chat header
     * @return The response from the AI provider or "fail: [reason]" if an error occurred
     */
    __declspec(dllexport) const char* __stdcall SendChatMessage(const char* chatHeaderGuid);
}