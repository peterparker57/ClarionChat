#pragma once

#include "Provider.h"
#include <string>

/**
 * Factory class for creating Provider instances.
 */
class ProviderFactory {
public:
    /**
     * Creates a Provider instance based on the provider name.
     * 
     * @param providerName The name of the provider
     * @return Pointer to a Provider instance, or nullptr if the provider is not supported
     */
    static Provider* createProvider(const std::string& providerName);
};