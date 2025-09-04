#include "ProviderFactory.h"
#include "AnthropicProvider.h"
#include "OpenAIProvider.h"
#include "OllamaProvider.h"
#include "GeminiProvider.h"
#include "DeepSeekProvider.h"
#include "Utils.h"
#include <algorithm>
#include <cctype>

Provider* ProviderFactory::createProvider(const std::string& providerName) {
    // Trim and convert to lowercase for case-insensitive comparison
    std::string trimmedName = Utils::trimString(providerName);
    std::string lowerName = trimmedName;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    // Check for Anthropic provider
    if (lowerName == "anthropic") {
        return new AnthropicProvider();
    }
    
    // Check for OpenAI provider
    if (lowerName == "openai") {
        return new OpenAIProvider();
    }
    
    // Check for Ollama provider
    if (lowerName == "ollama") {
        return new OllamaProvider();
    }
    
    // Check for Gemini provider
    if (lowerName == "gemini") {
        return new GeminiProvider();
    }
    
    // Check for DeepSeek provider
    if (lowerName == "deepseek") {
        return new DeepSeekProvider();
    }
    
    // Provider not supported
    return nullptr;
}