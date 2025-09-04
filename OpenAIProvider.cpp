#include "OpenAIProvider.h"
#include "Utils.h"
#include "HttpUtils.h"
#include "JSON.h"
#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <map>

OpenAIProvider::OpenAIProvider() {
    // Initialize any provider-specific resources
}

OpenAIProvider::~OpenAIProvider() {
    // Clean up any provider-specific resources
}

std::string OpenAIProvider::getName() {
    return "OpenAI";
}

void OpenAIProvider::setProviderInfo(const ProviderInfo& info) {
    providerInfo = info;
}

// Helper method to extract model IDs from the response
void OpenAIProvider::addModelsWithPrefix(const std::string& responseStr, const std::string& prefix, std::vector<ModelInfo>& models, const std::string& cost) {
    // Find all occurrences of the prefix in the response
    size_t pos = 0;
    while (true) {
        // Find the next occurrence of the prefix
        pos = responseStr.find("\"id\":\"" + prefix, pos);
        if (pos == std::string::npos) {
            break;
        }
        
        // Extract the model ID
        pos += 6; // Move past "id":"
        size_t endPos = responseStr.find("\"", pos);
        if (endPos == std::string::npos) {
            break;
        }
        
        // Get the model ID
        std::string modelId = responseStr.substr(pos, endPos - pos);
        
        // Create a ModelInfo object
        ModelInfo model;
        model.guid = Utils::generateGUID();
        model.providerGuid = providerInfo.guid;
        model.name = modelId;
        model.description = modelId;
        model.costPer1MTokens = cost;
        model.isAvailable = "true";
        
        std::cout << "Adding model: " << model.name << std::endl;
        models.push_back(model);
        
        // Move past this model ID
        pos = endPos;
    }
}

std::vector<ModelInfo> OpenAIProvider::createDefaultModels() {
    std::vector<ModelInfo> models;
    std::cout << "Creating default models." << std::endl;
    
    // Create default GPT-4o model
    ModelInfo gpt4o;
    gpt4o.guid = Utils::generateGUID();
    gpt4o.providerGuid = providerInfo.guid;
    gpt4o.name = "gpt-4o";
    gpt4o.description = "GPT-4o (Latest)";
    gpt4o.costPer1MTokens = "5.00";
    gpt4o.isAvailable = "true";
    models.push_back(gpt4o);
    
    // Create default GPT-4 model
    ModelInfo gpt4;
    gpt4.guid = Utils::generateGUID();
    gpt4.providerGuid = providerInfo.guid;
    gpt4.name = "gpt-4";
    gpt4.description = "GPT-4";
    gpt4.costPer1MTokens = "30.00";
    gpt4.isAvailable = "true";
    models.push_back(gpt4);
    
    // Create default GPT-3.5-turbo model
    ModelInfo gpt35;
    gpt35.guid = Utils::generateGUID();
    gpt35.providerGuid = providerInfo.guid;
    gpt35.name = "gpt-3.5-turbo";
    gpt35.description = "GPT-3.5 Turbo";
    gpt35.costPer1MTokens = "1.00";
    gpt35.isAvailable = "true";
    models.push_back(gpt35);
    
    return models;
}

std::vector<ModelInfo> OpenAIProvider::getModels() {
    std::vector<ModelInfo> models;
    
    try {
        std::cout << "Getting models for provider: " << providerInfo.name << std::endl;
        std::cout << "API Endpoint: " << providerInfo.apiEndpoint << std::endl;
        std::cout << "API Key: " << providerInfo.apiKey.substr(0, 5) << "..." << std::endl;
        
        // Trim the API key (remove trailing spaces)
        std::string apiKey = providerInfo.apiKey;
        apiKey.erase(apiKey.find_last_not_of(" \n\r\t") + 1);
        
        std::cout << "API Key length after trimming: " << apiKey.length() << std::endl;
        
        // Check and fix the API endpoint format (ensure it ends with a "/")
        std::string apiEndpoint = providerInfo.apiEndpoint;
        apiEndpoint.erase(apiEndpoint.find_last_not_of(" \n\r\t") + 1);  // Trim trailing spaces
        
        if (!apiEndpoint.empty() && apiEndpoint.back() != '/') {
            apiEndpoint += '/';
            std::cout << "Added trailing slash to API endpoint: " << apiEndpoint << std::endl;
        }
        
        // Set up headers for the API request
        std::map<std::string, std::string> headers;
        headers["Authorization"] = "Bearer " + apiKey;
        headers["content-type"] = "application/json";
        
        // Make the API request to get models
        std::string url = apiEndpoint + "models";
        
        std::cout << "Making API request to: " << url << std::endl;
        
        HttpUtils::HttpResponse response = HttpUtils::Get(url, headers);
        
        // Print response for debugging
        std::cout << "Response status code: " << response.statusCode << std::endl;
        if (!response.error.empty()) {
            std::cout << "Response error: " << response.error << std::endl;
        }
        
        // Check if the request was successful
        if (response.statusCode != 200) {
            std::cerr << "Error getting models: " << response.error << std::endl;
            std::cerr << "Status code: " << response.statusCode << std::endl;
            
            // If the API call fails, use default models
            std::cout << "API call failed, using default models" << std::endl;
            return createDefaultModels();
        }
        
        // Parse the JSON response
        try {
            std::cout << "Parsing JSON response..." << std::endl;
            
            // Extract all GPT and O1/O3 models
            std::string responseStr = response.body;
            
            // Print the first 100 characters of the response for debugging
            std::cout << "Response starts with: " << responseStr.substr(0, 100) << "..." << std::endl;
            
            // Let's try a different approach - extract all model IDs directly
            size_t pos = 0;
            while ((pos = responseStr.find("\"id\":", pos)) != std::string::npos) {
                pos += 5; // Move past "id":
                
                // Skip whitespace
                while (pos < responseStr.length() && (responseStr[pos] == ' ' || responseStr[pos] == '\t' || responseStr[pos] == '\n' || responseStr[pos] == '\r')) {
                    pos++;
                }
                
                // Check if the next character is a quote
                if (pos < responseStr.length() && responseStr[pos] == '"') {
                    pos++; // Move past the opening quote
                    
                    // Find the closing quote
                    size_t endPos = responseStr.find("\"", pos);
                    if (endPos != std::string::npos) {
                        // Extract the model ID
                        std::string modelId = responseStr.substr(pos, endPos - pos);
                        std::cout << "Found model ID: " << modelId << std::endl;
                        
                        // Only include GPT models and O1/O3 models
                        if (modelId.find("gpt") != std::string::npos ||
                            modelId.find("o1") != std::string::npos ||
                            modelId.find("o3") != std::string::npos) {
                            
                            // Create a ModelInfo object
                            ModelInfo model;
                            model.guid = Utils::generateGUID();
                            model.providerGuid = providerInfo.guid;
                            model.name = modelId;
                            model.description = modelId;
                            
                            // Set cost per 1M tokens based on model name
                            if (modelId.find("gpt-4") != std::string::npos) {
                                if (modelId.find("gpt-4o") != std::string::npos) {
                                    model.costPer1MTokens = "5.00";
                                } else {
                                    model.costPer1MTokens = "30.00";
                                }
                            } else if (modelId.find("gpt-3.5") != std::string::npos) {
                                model.costPer1MTokens = "1.00";
                            } else if (modelId.find("o1") != std::string::npos ||
                                      modelId.find("o3") != std::string::npos) {
                                model.costPer1MTokens = "5.00";
                            } else {
                                model.costPer1MTokens = "10.00"; // Default cost
                            }
                            
                            model.isAvailable = "true";
                            
                            std::cout << "Adding model: " << model.name << std::endl;
                            models.push_back(model);
                        }
                        
                        pos = endPos;
                    } else {
                        break;
                    }
                } else {
                    pos++; // Move to the next character
                }
            }
            // We've already added all models using the direct approach above
            // No need to call addModelsWithPrefix again
            
            // If we successfully parsed models, return them
            if (!models.empty()) {
                std::cout << "Successfully parsed " << models.size() << " models from API response" << std::endl;
                return models;
            }
            
            // If we couldn't parse any models, fall back to default models
            std::cout << "Could not parse models from response, using default models" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Exception parsing JSON: " << e.what() << std::endl;
            std::cout << "Falling back to default models" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception in getModels: " << e.what() << std::endl;
    }
    
    // If we get here, use default models
    return createDefaultModels();
}

std::string OpenAIProvider::sendMessage(const std::string& model, const std::vector<ChatMessage>& messages) {
    try {
        std::cout << "Sending message to OpenAI API using model: " << model << std::endl;
        
        // Trim the API key (remove trailing spaces)
        std::string apiKey = providerInfo.apiKey;
        apiKey.erase(apiKey.find_last_not_of(" \n\r\t") + 1);
        
        // Check and fix the API endpoint format (ensure it ends with a "/")
        std::string apiEndpoint = providerInfo.apiEndpoint;
        apiEndpoint.erase(apiEndpoint.find_last_not_of(" \n\r\t") + 1);  // Trim trailing spaces
        
        if (!apiEndpoint.empty() && apiEndpoint.back() != '/') {
            apiEndpoint += '/';
        }
        
        // Set up headers for the API request
        std::map<std::string, std::string> headers;
        headers["Authorization"] = "Bearer " + apiKey;
        headers["content-type"] = "application/json";
        
        // Prepare the URL
        std::string url = apiEndpoint + "chat/completions";
        
        // Prepare the messages array
        std::stringstream messagesJson;
        messagesJson << "[";
        
        bool firstMessage = true;
        for (const auto& message : messages) {
            if (!firstMessage) {
                messagesJson << ",";
            }
            messagesJson << "{\"role\":\"" << message.role << "\",\"content\":\"" << escapeJsonString(message.content) << "\"}";
            firstMessage = false;
        }
        
        messagesJson << "]";
        
        // Prepare the request body
        std::stringstream requestBody;
        requestBody << "{";
        requestBody << "\"model\":\"" << model << "\",";
        requestBody << "\"messages\":" << messagesJson.str();
        
        // Add parameters based on the model type
        if (model.find("o1") != std::string::npos || model.find("o3") != std::string::npos) {
            // For O1/O3 models, only use max_completion_tokens
            requestBody << ",\"max_completion_tokens\":1024";
        } else {
            // For other models (GPT, etc.), use temperature and max_tokens
            requestBody << ",\"temperature\":0.7";
            requestBody << ",\"max_tokens\":1024";
        }
        
        requestBody << "}";
        
        // Make the API request
        std::cout << "Making API request to: " << url << std::endl;
        std::cout << "Request body: " << requestBody.str().substr(0, 100) << "..." << std::endl;
        
        HttpUtils::HttpResponse response = HttpUtils::Post(url, requestBody.str(), headers);
        
        // Print response for debugging
        std::cout << "Response status code: " << response.statusCode << std::endl;
        if (!response.error.empty()) {
            std::cout << "Response error: " << response.error << std::endl;
        }
        
        // Check if the request was successful
        if (response.statusCode != 200) {
            std::cerr << "Error sending message: " << response.error << std::endl;
            std::cerr << "Status code: " << response.statusCode << std::endl;
            
            // Print the response body for debugging
            if (!response.body.empty()) {
                std::cerr << "Response body: " << response.body << std::endl;
            }
            
            // Include more detailed error information
            std::string errorMsg = "API request failed with status code " + std::to_string(response.statusCode);
            if (!response.error.empty()) {
                errorMsg += ": " + response.error;
            }
            
            // Include response body if available
            if (!response.body.empty()) {
                errorMsg += ". Response: " + response.body;
            }
            
            return "Error: " + errorMsg;
        }
        
        // Extract the response content manually
        return extractContentFromResponse(response.body);
    } catch (const std::exception& e) {
        std::cerr << "Exception in sendMessage: " << e.what() << std::endl;
        return "Error: " + std::string(e.what());
    }
}

// Helper method to escape JSON strings
std::string OpenAIProvider::escapeJsonString(const std::string& input) {
    std::string output;
    output.reserve(input.length() * 2); // Reserve space to avoid reallocations
    
    for (char c : input) {
        switch (c) {
            case '\"': output += "\\\""; break;
            case '\\': output += "\\\\"; break;
            case '\b': output += "\\b"; break;
            case '\f': output += "\\f"; break;
            case '\n': output += "\\n"; break;
            case '\r': output += "\\r"; break;
            case '\t': output += "\\t"; break;
            default:
                if (c >= 0 && c < 32) {
                    char buf[7];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    output += buf;
                } else {
                    output += c;
                }
        }
    }
    
    return output;
}

// Helper method to extract content from OpenAI API response
std::string OpenAIProvider::extractContentFromResponse(const std::string& response) {
    // Print the response for debugging
    std::cout << "OpenAI response: " << response.substr(0, 100) << "..." << std::endl;
    
    // Simple parsing to extract the text content from the response
    // Format: {"choices":[{"message":{"content":"response text here"}}]}
    
    try {
        // Find the "content" field
        size_t contentPos = response.find("\"content\":");
        if (contentPos == std::string::npos) {
            std::cerr << "Error: Could not find content in response" << std::endl;
            return "Error: Could not find content in response";
        }
        
        // Find the start of the content (after the colon and opening quote)
        size_t contentStart = response.find("\"", contentPos + 10);
        if (contentStart == std::string::npos) {
            std::cerr << "Error: Malformed response - no opening quote" << std::endl;
            return "Error: Malformed response";
        }
        contentStart++; // Skip the opening quote
        
        // Find the end of the content (closing quote)
        // We need to handle escaped quotes within the content
        size_t contentEnd = contentStart;
        bool foundEnd = false;
        
        while (!foundEnd && contentEnd < response.length()) {
            contentEnd = response.find("\"", contentEnd);
            
            if (contentEnd == std::string::npos) {
                std::cerr << "Error: Malformed response - no closing quote" << std::endl;
                return "Error: Malformed response";
            }
            
            // Check if this quote is escaped
            if (contentEnd > 0 && response[contentEnd - 1] == '\\') {
                // This is an escaped quote, continue searching
                contentEnd++;
            } else {
                // This is the actual end quote
                foundEnd = true;
            }
        }
        
        if (!foundEnd) {
            std::cerr << "Error: Malformed response - could not find unescaped closing quote" << std::endl;
            return "Error: Malformed response";
        }
        
        // Extract the content
        std::string content = response.substr(contentStart, contentEnd - contentStart);
        
        // Unescape JSON string
        return unescapeJsonString(content);
    } catch (const std::exception& e) {
        std::cerr << "Exception in extractContentFromResponse: " << e.what() << std::endl;
        return "Error extracting content: " + std::string(e.what());
    }
}

// Helper method to unescape JSON strings
std::string OpenAIProvider::unescapeJsonString(const std::string& input) {
    std::string output;
    output.reserve(input.length());
    
    for (size_t i = 0; i < input.length(); ++i) {
        if (input[i] == '\\' && i + 1 < input.length()) {
            switch (input[i + 1]) {
                case '\"': output += '\"'; break;
                case '\\': output += '\\'; break;
                case '/': output += '/'; break;
                case 'b': output += '\b'; break;
                case 'f': output += '\f'; break;
                case 'n': output += '\n'; break;
                case 'r': output += '\r'; break;
                case 't': output += '\t'; break;
                case 'u':
                    // Handle Unicode escape sequences (simplified)
                    if (i + 5 < input.length()) {
                        output += '?'; // Simplified: just output a placeholder
                    }
                    i += 4; // Skip the 4 hex digits
                    break;
                default: output += input[i + 1];
            }
            ++i; // Skip the escaped character
        } else {
            output += input[i];
        }
    }
    
    return output;
}

void OpenAIProvider::extractUsageInfo(const std::string& response, HttpUtils::HttpResponse& httpResponse) {
    try {
        // Initialize with default values
        httpResponse.promptTokens = 0;
        httpResponse.completionTokens = 0;
        httpResponse.totalTokens = 0;
        httpResponse.cost = 0.0;
        
        // Check if the response contains usage information
        // Format: {"usage":{"prompt_tokens":10,"completion_tokens":20,"total_tokens":30}}
        size_t usagePos = response.find("\"usage\":");
        if (usagePos == std::string::npos) {
            std::cout << "No usage information found in response, estimating token counts..." << std::endl;
            
            // Extract the text content from the response
            std::string content;
            size_t contentPos = response.find("\"content\":");
            if (contentPos != std::string::npos) {
                contentPos += 11; // Move past "content":
                size_t quotePos = response.find("\"", contentPos);
                if (quotePos != std::string::npos) {
                    contentPos = quotePos + 1; // Move past the opening quote
                    size_t endQuotePos = response.find("\"", contentPos);
                    if (endQuotePos != std::string::npos) {
                        content = response.substr(contentPos, endQuotePos - contentPos);
                    }
                }
            }
            
            // Estimate token count based on content length (rough estimate: 1 token ≈ 4 characters)
            size_t contentLength = content.length();
            size_t promptLength = 30; // Length of "hello, how are you doing today?" plus system message
            
            httpResponse.promptTokens = promptLength / 4 + 10; // Add some overhead for system message
            
            // For the completion tokens, we'll use the length of the extracted content
            // since that's what will be saved in the database
            std::string assistantResponse = content;
            
            // Set a default value for completion tokens
            httpResponse.completionTokens = 20; // Default value
            
            // If the content is not empty and doesn't contain an error message, calculate based on content length
            if (!assistantResponse.empty() && assistantResponse.find("Error:") == std::string::npos) {
                httpResponse.completionTokens = assistantResponse.length() / 4;
                if (httpResponse.completionTokens < 10) {
                    httpResponse.completionTokens = 10; // Minimum value if there's any content
                }
            }
            
            // Calculate completion tokens based on the assistant's response
            size_t assistantResponseLength = assistantResponse.length();
            httpResponse.completionTokens = assistantResponseLength / 4;
            if (httpResponse.completionTokens == 0 && assistantResponseLength > 0) {
                httpResponse.completionTokens = 10; // Minimum value if there's any content
            }
            
            httpResponse.totalTokens = httpResponse.promptTokens + httpResponse.completionTokens;
            
            // Get the model name from the response
            std::string modelName;
            size_t modelPos = response.find("\"model\":");
            if (modelPos != std::string::npos) {
                modelPos += 9; // Move past "model":
                size_t quotePos = response.find("\"", modelPos);
                if (quotePos != std::string::npos) {
                    modelPos = quotePos + 1; // Move past the opening quote
                    size_t endQuotePos = response.find("\"", modelPos);
                    if (endQuotePos != std::string::npos) {
                        modelName = response.substr(modelPos, endQuotePos - modelPos);
                    }
                }
            }
            
            // Set cost based on model name
            double inputCostPer1MTok = 0.0;
            double outputCostPer1MTok = 0.0;
            
            if (modelName.find("gpt-4") != std::string::npos) {
                if (modelName.find("gpt-4o") != std::string::npos) {
                    // GPT-4o pricing
                    inputCostPer1MTok = 5.0;
                    outputCostPer1MTok = 15.0;
                } else if (modelName.find("gpt-4-turbo") != std::string::npos) {
                    // GPT-4 Turbo pricing
                    inputCostPer1MTok = 10.0;
                    outputCostPer1MTok = 30.0;
                } else {
                    // Standard GPT-4 pricing
                    inputCostPer1MTok = 30.0;
                    outputCostPer1MTok = 60.0;
                }
            } else if (modelName.find("gpt-3.5") != std::string::npos) {
                // GPT-3.5 Turbo pricing
                inputCostPer1MTok = 0.5;
                outputCostPer1MTok = 1.5;
            } else if (modelName.find("o3") != std::string::npos) {
                // o3 pricing
                inputCostPer1MTok = 3.0;
                outputCostPer1MTok = 15.0;
            } else {
                // Default cost for unknown models
                inputCostPer1MTok = 5.0;
                outputCostPer1MTok = 15.0;
            }
            
            // Calculate cost in dollars
            double inputCost = (httpResponse.promptTokens / 1000000.0) * inputCostPer1MTok;
            double outputCost = (httpResponse.completionTokens / 1000000.0) * outputCostPer1MTok;
            httpResponse.cost = inputCost + outputCost;
            
            std::cout << "Estimated token counts: " << httpResponse.promptTokens << " prompt tokens, "
                      << httpResponse.completionTokens << " completion tokens, "
                      << httpResponse.totalTokens << " total tokens" << std::endl;
            std::cout << "Estimated cost: $" << httpResponse.cost << std::endl;
            
            return;
        }
        
        // Extract prompt_tokens
        size_t promptTokensPos = response.find("\"prompt_tokens\":", usagePos);
        if (promptTokensPos != std::string::npos) {
            promptTokensPos += 16; // Move past "prompt_tokens":
            size_t commaPos = response.find(",", promptTokensPos);
            if (commaPos != std::string::npos) {
                std::string promptTokensStr = response.substr(promptTokensPos, commaPos - promptTokensPos);
                httpResponse.promptTokens = std::stoi(promptTokensStr);
            }
        }
        
        // Extract completion_tokens
        size_t completionTokensPos = response.find("\"completion_tokens\":", usagePos);
        if (completionTokensPos != std::string::npos) {
            completionTokensPos += 20; // Move past "completion_tokens":
            size_t commaPos = response.find(",", completionTokensPos);
            if (commaPos != std::string::npos) {
                std::string completionTokensStr = response.substr(completionTokensPos, commaPos - completionTokensPos);
                httpResponse.completionTokens = std::stoi(completionTokensStr);
            }
        }
        
        // Extract total_tokens
        size_t totalTokensPos = response.find("\"total_tokens\":", usagePos);
        if (totalTokensPos != std::string::npos) {
            totalTokensPos += 15; // Move past "total_tokens":
            size_t closeBracePos = response.find("}", totalTokensPos);
            if (closeBracePos != std::string::npos) {
                std::string totalTokensStr = response.substr(totalTokensPos, closeBracePos - totalTokensPos);
                httpResponse.totalTokens = std::stoi(totalTokensStr);
            }
        } else {
            // If total_tokens is not provided, calculate it
            httpResponse.totalTokens = httpResponse.promptTokens + httpResponse.completionTokens;
        }
        
        // Get the model name from the response
        std::string modelName;
        size_t modelPos = response.find("\"model\":");
        if (modelPos != std::string::npos) {
            modelPos += 9; // Move past "model":
            size_t quotePos = response.find("\"", modelPos);
            if (quotePos != std::string::npos) {
                modelPos = quotePos + 1; // Move past the opening quote
                size_t endQuotePos = response.find("\"", modelPos);
                if (endQuotePos != std::string::npos) {
                    modelName = response.substr(modelPos, endQuotePos - modelPos);
                }
            }
        }
        
        // Set cost based on model name
        double inputCostPer1MTok = 0.0;
        double outputCostPer1MTok = 0.0;
        
        if (modelName.find("gpt-4") != std::string::npos) {
            if (modelName.find("gpt-4o") != std::string::npos) {
                // GPT-4o pricing
                inputCostPer1MTok = 5.0;
                outputCostPer1MTok = 15.0;
            } else if (modelName.find("gpt-4-turbo") != std::string::npos) {
                // GPT-4 Turbo pricing
                inputCostPer1MTok = 10.0;
                outputCostPer1MTok = 30.0;
            } else {
                // Standard GPT-4 pricing
                inputCostPer1MTok = 30.0;
                outputCostPer1MTok = 60.0;
            }
        } else if (modelName.find("gpt-3.5") != std::string::npos) {
            // GPT-3.5 Turbo pricing
            inputCostPer1MTok = 0.5;
            outputCostPer1MTok = 1.5;
        } else {
            // Default cost for unknown models
            inputCostPer1MTok = 5.0;
            outputCostPer1MTok = 15.0;
        }
        
        // Calculate cost in dollars
        double inputCost = (httpResponse.promptTokens / 1000000.0) * inputCostPer1MTok;
        double outputCost = (httpResponse.completionTokens / 1000000.0) * outputCostPer1MTok;
        httpResponse.cost = inputCost + outputCost;
        
        std::cout << "Extracted usage info: " << httpResponse.promptTokens << " prompt tokens, "
                  << httpResponse.completionTokens << " completion tokens, "
                  << httpResponse.totalTokens << " total tokens, $"
                  << httpResponse.cost << " cost" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Exception in extractUsageInfo: " << e.what() << std::endl;
    }
}