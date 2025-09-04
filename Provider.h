#pragma once

#include <string>
#include <vector>
#include "DatabaseManager.h"
#include "HttpUtils.h"

// Structure to hold chat message information
struct ChatMessage {
    std::string role;
    std::string content;
};

/**
 * Provider interface class.
 * This abstract class defines the interface for all provider implementations.
 */
class Provider {
protected:
    int lastStatusCode = 0; // Store the last HTTP status code
    
public:
    /**
     * Virtual destructor.
     */
    virtual ~Provider() {}
    
    /**
     * Gets the last HTTP status code from API calls.
     *
     * @return The last HTTP status code
     */
    int getLastStatusCode() const {
        return lastStatusCode;
    }
    
    /**
     * Gets the list of models from the provider.
     * 
     * @return Vector of ModelInfo structures containing model data
     */
    virtual std::vector<ModelInfo> getModels() = 0;
    
    /**
     * Sets the provider information.
     * 
     * @param info ProviderInfo structure containing provider data
     */
    virtual void setProviderInfo(const ProviderInfo& info) = 0;
    
    /**
     * Gets the provider name.
     * 
     * @return Provider name
     */
    virtual std::string getName() = 0;
    
    /**
     * Sends a message to the provider and returns the response.
     * 
     * @param model The model to use for the message
     * @param messages Vector of ChatMessage structures containing the conversation history
     * @return The response from the provider
     */
    virtual std::string sendMessage(const std::string& model, const std::vector<ChatMessage>& messages) = 0;
   
   /**
    * Extracts usage information from the provider's response.
    *
    * @param response The response from the provider
    * @param httpResponse HttpResponse structure to populate with usage information
    */
   virtual void extractUsageInfo(const std::string& response, HttpUtils::HttpResponse& httpResponse) = 0;
};