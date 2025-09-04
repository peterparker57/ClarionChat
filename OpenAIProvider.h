#pragma once

#include "Provider.h"

/**
 * OpenAI provider implementation.
 */
class OpenAIProvider : public Provider {
private:
    ProviderInfo providerInfo;
    
    // Helper methods for JSON handling
    std::string escapeJsonString(const std::string& input);
    std::string unescapeJsonString(const std::string& input);
    std::string extractContentFromResponse(const std::string& response);
    void addModelsWithPrefix(const std::string& responseStr, const std::string& prefix, std::vector<ModelInfo>& models, const std::string& cost);
    std::vector<ModelInfo> createDefaultModels();
    void extractUsageInfo(const std::string& response, HttpUtils::HttpResponse& httpResponse) override;

public:
    /**
     * Constructor.
     */
    OpenAIProvider();
    
    /**
     * Destructor.
     */
    ~OpenAIProvider() override;
    
    /**
     * Gets the list of models from the OpenAI provider.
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
     * Sends a message to the OpenAI provider and returns the response.
     * 
     * @param model The model to use for the message
     * @param messages Vector of ChatMessage structures containing the conversation history
     * @return The response from the provider
     */
    std::string sendMessage(const std::string& model, const std::vector<ChatMessage>& messages) override;
};