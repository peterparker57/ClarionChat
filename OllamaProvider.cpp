#include "OllamaProvider.h"
#include "Utils.h"
#include "HttpUtils.h"
#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <map>

OllamaProvider::OllamaProvider() {
    // Initialize any provider-specific resources
}

OllamaProvider::~OllamaProvider() {
    // Clean up any provider-specific resources
}

std::string OllamaProvider::getName() {
    return "Ollama";
}

void OllamaProvider::setProviderInfo(const ProviderInfo& info) {
    providerInfo = info;
}

std::vector<ModelInfo> OllamaProvider::createDefaultModels() {
    std::vector<ModelInfo> models;
    std::cout << "Creating default models." << std::endl;
    
    // Create default Llama2 model
    ModelInfo llama2;
    llama2.guid = Utils::generateGUID();
    llama2.providerGuid = providerInfo.guid;
    llama2.name = "llama2";
    llama2.description = "Llama 2";
    llama2.costPer1MTokens = "0.00";
    llama2.isAvailable = "true";
    models.push_back(llama2);
    
    // Create default Mistral model
    ModelInfo mistral;
    mistral.guid = Utils::generateGUID();
    mistral.providerGuid = providerInfo.guid;
    mistral.name = "mistral";
    mistral.description = "Mistral";
    mistral.costPer1MTokens = "0.00";
    mistral.isAvailable = "true";
    models.push_back(mistral);
    
    // Create default Llama3 model
    ModelInfo llama3;
    llama3.guid = Utils::generateGUID();
    llama3.providerGuid = providerInfo.guid;
    llama3.name = "llama3";
    llama3.description = "Llama 3";
    llama3.costPer1MTokens = "0.00";
    llama3.isAvailable = "true";
    models.push_back(llama3);
    
    return models;
}

std::vector<ModelInfo> OllamaProvider::getModels() {
    std::vector<ModelInfo> models;
    
    try {
        std::cout << "Getting models for provider: " << providerInfo.name << std::endl;
        std::cout << "API Endpoint: " << providerInfo.apiEndpoint << std::endl;
        
        // Check and fix the API endpoint format (ensure it ends with a "/")
        std::string apiEndpoint = providerInfo.apiEndpoint;
        apiEndpoint.erase(apiEndpoint.find_last_not_of(" \n\r\t") + 1);  // Trim trailing spaces
        
        if (!apiEndpoint.empty() && apiEndpoint.back() != '/') {
            apiEndpoint += '/';
            std::cout << "Added trailing slash to API endpoint: " << apiEndpoint << std::endl;
        }
        
        // Set up headers for the API request
        std::map<std::string, std::string> headers;
        headers["content-type"] = "application/json";
        
        // Make the API request to get models
        std::string url = apiEndpoint + "api/tags";
        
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
        
        // Parse the JSON response using simple string manipulation
        try {
            std::cout << "Parsing JSON response..." << std::endl;
            std::cout << "Response body: " << response.body << std::endl;
            
            // Simple parsing to extract model names
            std::string responseStr = response.body;
            size_t pos = 0;
            
            // Look for model names in the format "name":"model-name"
            while ((pos = responseStr.find("\"name\":\"", pos)) != std::string::npos) {
                pos += 8; // Move past "name":"
                size_t endPos = responseStr.find("\"", pos);
                if (endPos != std::string::npos) {
                    std::string modelName = responseStr.substr(pos, endPos - pos);
                    
                    // Create a ModelInfo object
                    ModelInfo model;
                    model.guid = Utils::generateGUID();
                    model.providerGuid = providerInfo.guid;
                    model.name = modelName;
                    model.description = modelName;
                    model.costPer1MTokens = "0.00"; // Local models are free
                    model.isAvailable = "true";
                    
                    std::cout << "Adding model: " << model.name << std::endl;
                    models.push_back(model);
                    
                    pos = endPos;
                } else {
                    break;
                }
            }
            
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

std::string OllamaProvider::sendMessage(const std::string& model, const std::vector<ChatMessage>& messages) {
    try {
        std::cout << "Sending message to Ollama API using model: " << model << std::endl;
        
        // Check and fix the API endpoint format (ensure it ends with a "/")
        std::string apiEndpoint = providerInfo.apiEndpoint;
        apiEndpoint.erase(apiEndpoint.find_last_not_of(" \n\r\t") + 1);  // Trim trailing spaces
        
        if (!apiEndpoint.empty() && apiEndpoint.back() != '/') {
            apiEndpoint += '/';
        }
        
        // Set up headers for the API request
        std::map<std::string, std::string> headers;
        headers["content-type"] = "application/json";
        
        // Prepare the URL
        std::string url = apiEndpoint + "api/chat";
        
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
        
        // Prepare the request body with performance optimizations
        std::stringstream requestBody;
        requestBody << "{";
        requestBody << "\"model\":\"" << model << "\",";
        requestBody << "\"messages\":" << messagesJson.str() << ",";
        
        // Add performance parameters
        requestBody << "\"stream\":false,";
        requestBody << "\"num_predict\":100,"; // Limit token generation for faster responses
        requestBody << "\"temperature\":0.7,"; // Standard temperature
        requestBody << "\"top_k\":40,"; // Limit vocabulary for faster responses
        requestBody << "\"top_p\":0.9"; // Nucleus sampling for better quality/speed balance
        
        requestBody << "}";
        
        // Make the API request
        std::cout << "Making API request to: " << url << std::endl;
        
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
std::string OllamaProvider::escapeJsonString(const std::string& input) {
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

// Helper method to extract content from Ollama API response
std::string OllamaProvider::extractContentFromResponse(const std::string& response) {
    // Print the response for debugging
    std::cout << "Ollama response: " << response.substr(0, 100) << "..." << std::endl;
    
    // Simple parsing to extract the text content from the response
    // Format: {"message":{"role":"assistant","content":"response text here"}}
    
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
std::string OllamaProvider::unescapeJsonString(const std::string& input) {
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

void OllamaProvider::extractUsageInfo(const std::string& response, HttpUtils::HttpResponse& httpResponse) {
    try {
        // Initialize with default values
        httpResponse.promptTokens = 0;
        httpResponse.completionTokens = 0;
        httpResponse.totalTokens = 0;
        httpResponse.cost = 0.0; // Ollama is free, so cost is always 0
        
        // Check if the response contains token information
        // Format varies, but may include: {"prompt_eval_count":10,"eval_count":20}
        
        // Extract prompt_eval_count (prompt tokens)
        size_t promptTokensPos = response.find("\"prompt_eval_count\":");
        if (promptTokensPos != std::string::npos) {
            promptTokensPos += 19; // Move past "prompt_eval_count":
            size_t commaPos = response.find(",", promptTokensPos);
            if (commaPos != std::string::npos) {
                std::string promptTokensStr = response.substr(promptTokensPos, commaPos - promptTokensPos);
                httpResponse.promptTokens = std::stoi(promptTokensStr);
            }
        }
        
        // Extract eval_count (completion tokens)
        size_t evalCountPos = response.find("\"eval_count\":");
        if (evalCountPos != std::string::npos) {
            evalCountPos += 13; // Move past "eval_count":
            size_t commaOrBracePos = response.find_first_of(",}", evalCountPos);
            if (commaOrBracePos != std::string::npos) {
                std::string evalCountStr = response.substr(evalCountPos, commaOrBracePos - evalCountPos);
                httpResponse.completionTokens = std::stoi(evalCountStr);
            }
        }
        
        // Calculate total tokens
        httpResponse.totalTokens = httpResponse.promptTokens + httpResponse.completionTokens;
        
        // Ollama is free, so cost is always 0
        httpResponse.cost = 0.0;
        
        std::cout << "Extracted usage info: " << httpResponse.promptTokens << " prompt tokens, "
                  << httpResponse.completionTokens << " completion tokens, "
                  << httpResponse.totalTokens << " total tokens, $"
                  << httpResponse.cost << " cost (Ollama is free)" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Exception in extractUsageInfo: " << e.what() << std::endl;
    }
}