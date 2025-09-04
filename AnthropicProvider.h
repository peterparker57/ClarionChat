#pragma once

#include "Provider.h"

/**
 * Anthropic provider implementation.
 */
class AnthropicProvider : public Provider {
private:
    ProviderInfo providerInfo;
    
    // Helper methods for JSON handling
    std::string escapeJsonString(const std::string& input);
    std::string unescapeJsonString(const std::string& input);
    std::vector<ModelInfo> createDefaultModels();
    std::string extractContentFromResponse(const std::string& response);
    void extractUsageInfo(const std::string& response, HttpUtils::HttpResponse& httpResponse) override;

public:
    /**
     * Constructor.
     */
    AnthropicProvider();
    
    /**
     * Destructor.
     */
    ~AnthropicProvider() override;
    
    /**
     * Gets the list of models from the Anthropic provider.
     * 
     * @return Vector of ModelInfo structures containing model data
     */
    std::vector<ModelInfo> getModels() override;
    
    /**
     * Sets the provider information.
     * 
     * @param info ProviderInfo structure containing provider data
     */
    void setProviderInfo(const ProviderInfo& info) override;
    
    /**
     * Gets the provider name.
     * 
     * @return Provider name
     */
    std::string getName() override;
    
    /**
     * Sends a message to the Anthropic provider and returns the response.
     * 
     * @param model The model to use for the message
     * @param messages Vector of ChatMessage structures containing the conversation history
     * @return The response from the provider
     */
    std::string sendMessage(const std::string& model, const std::vector<ChatMessage>& messages) override;
};