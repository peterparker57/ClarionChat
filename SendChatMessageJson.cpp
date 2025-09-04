#include "ClarionChat.h"
#include "ProviderFactory.h"
#include "Provider.h"
#include "Utils.h"
#include <windows.h>
#include <sstream>
#include <iostream>
#include <algorithm>

// Forward declaration of escapeJsonString function
extern std::string escapeJsonString(const std::string& input);

// Forward declaration of helper functions
extern const char* createErrorResponse(const std::string& errorMessage);
extern const char* createContentResponse(const std::string& content);

const char* __stdcall SendChatMessageJson(const char* chatInfoJson) {
    try {
        std::cout << "SendChatMessageJson called with JSON: " << chatInfoJson << std::endl;
        
        // Parse the chat info JSON
        if (!chatInfoJson) {
            return createErrorResponse("Chat info JSON is null");
        }
        
        // Parse the JSON string to extract provider info, chat header, and chat detail
        std::string providerName;
        std::string apiKey;
        std::string apiEndpoint;
        std::string systemContent;
        std::string modelName;
        std::vector<ChatMessage> messages;
        
        try {
            // Simple parsing of the JSON string
            std::string jsonStr(chatInfoJson);
            
            // Extract provider information - handle different JSON formats
            size_t providerPos = jsonStr.find("\"Provider\"");
            if (providerPos == std::string::npos) {
                return createErrorResponse("Missing Provider object in JSON");
            }
            
            // Find the opening brace after "Provider"
            size_t providerObjStart = jsonStr.find("{", providerPos);
            if (providerObjStart == std::string::npos) {
                return createErrorResponse("Invalid Provider object format in JSON");
            }
            
            // Set providerPos to the start of the Provider object
            providerPos = providerObjStart;
            
            // Extract provider name
            size_t namePos = jsonStr.find("\"name\"", providerPos);
            if (namePos != std::string::npos) {
                // Find the colon after "name"
                size_t colonPos = jsonStr.find(":", namePos);
                if (colonPos != std::string::npos) {
                    // Find the opening quote after the colon
                    namePos = jsonStr.find("\"", colonPos);
                    if (namePos != std::string::npos) {
                        size_t nameEndPos = jsonStr.find("\"", namePos + 1);
                        if (nameEndPos != std::string::npos) {
                            providerName = jsonStr.substr(namePos + 1, nameEndPos - namePos - 1);
                        }
                    }
                }
            }
            
            // Extract API key
            size_t keyPos = jsonStr.find("\"api_key\"", providerPos);
            if (keyPos != std::string::npos) {
                // Find the colon after "api_key"
                size_t colonPos = jsonStr.find(":", keyPos);
                if (colonPos != std::string::npos) {
                    // Find the opening quote after the colon
                    keyPos = jsonStr.find("\"", colonPos);
                    if (keyPos != std::string::npos) {
                        size_t keyEndPos = jsonStr.find("\"", keyPos + 1);
                        if (keyEndPos != std::string::npos) {
                            apiKey = jsonStr.substr(keyPos + 1, keyEndPos - keyPos - 1);
                            
                            // Remove any trailing whitespace or newlines
                            size_t lastNonSpace = apiKey.find_last_not_of(" \t\r\n");
                            if (lastNonSpace != std::string::npos) {
                                apiKey = apiKey.substr(0, lastNonSpace + 1);
                            }
                        }
                    }
                }
            }
            
            // Extract API endpoint
            size_t endpointPos = jsonStr.find("\"api_endpoint\"", providerPos);
            if (endpointPos != std::string::npos) {
                // Find the colon after "api_endpoint"
                size_t colonPos = jsonStr.find(":", endpointPos);
                if (colonPos != std::string::npos) {
                    // Find the opening quote after the colon
                    endpointPos = jsonStr.find("\"", colonPos);
                    if (endpointPos != std::string::npos) {
                        size_t endpointEndPos = jsonStr.find("\"", endpointPos + 1);
                        if (endpointEndPos != std::string::npos) {
                            apiEndpoint = jsonStr.substr(endpointPos + 1, endpointEndPos - endpointPos - 1);
                        }
                    }
                }
            }
            
            // Extract chat header information
            size_t headerPos = jsonStr.find("\"aiChatHeader\"");
            if (headerPos != std::string::npos) {
                // Find the opening brace after "aiChatHeader"
                size_t headerObjStart = jsonStr.find("{", headerPos);
                if (headerObjStart != std::string::npos) {
                    // Set headerPos to the start of the header object
                    headerPos = headerObjStart;
                    
                    // Extract system content
                    size_t systemPos = jsonStr.find("\"SystemContent\"", headerPos);
                    if (systemPos != std::string::npos) {
                        // Find the colon after "SystemContent"
                        size_t colonPos = jsonStr.find(":", systemPos);
                        if (colonPos != std::string::npos) {
                            // Find the opening quote after the colon
                            systemPos = jsonStr.find("\"", colonPos);
                            if (systemPos != std::string::npos) {
                                size_t systemEndPos = jsonStr.find("\"", systemPos + 1);
                                if (systemEndPos != std::string::npos) {
                                    systemContent = jsonStr.substr(systemPos + 1, systemEndPos - systemPos - 1);
                                }
                            }
                        }
                    }
                    
                    // Extract model name
                    size_t modelPos = jsonStr.find("\"Model\"", headerPos);
                    if (modelPos != std::string::npos) {
                        // Find the colon after "Model"
                        size_t colonPos = jsonStr.find(":", modelPos);
                        if (colonPos != std::string::npos) {
                            // Find the opening quote after the colon
                            modelPos = jsonStr.find("\"", colonPos);
                            if (modelPos != std::string::npos) {
                                size_t modelEndPos = jsonStr.find("\"", modelPos + 1);
                                if (modelEndPos != std::string::npos) {
                                    modelName = jsonStr.substr(modelPos + 1, modelEndPos - modelPos - 1);
                                }
                            }
                        }
                    }
                }
            }
            
            // Extract chat detail information
            size_t detailPos = jsonStr.find("\"aiChatDetail\"");
            if (detailPos != std::string::npos) {
                // Find the opening bracket after "aiChatDetail"
                size_t arrayStart = jsonStr.find("[", detailPos);
                size_t arrayEnd = jsonStr.find("]", detailPos);
                
                if (arrayStart != std::string::npos && arrayEnd != std::string::npos) {
                    std::string detailArray = jsonStr.substr(arrayStart, arrayEnd - arrayStart + 1);
                    
                    // Find all chat detail objects
                    size_t pos = 0;
                    while ((pos = detailArray.find("{", pos)) != std::string::npos) {
                        size_t endPos = detailArray.find("}", pos);
                        if (endPos == std::string::npos) break;
                        
                        std::string detailObj = detailArray.substr(pos, endPos - pos + 1);
                        
                        // Extract role
                        std::string role;
                        size_t rolePos = detailObj.find("\"Role\"");
                        if (rolePos != std::string::npos) {
                            // Find the colon after "Role"
                            size_t colonPos = detailObj.find(":", rolePos);
                            if (colonPos != std::string::npos) {
                                // Find the opening quote after the colon
                                rolePos = detailObj.find("\"", colonPos);
                                if (rolePos != std::string::npos) {
                                    size_t roleEndPos = detailObj.find("\"", rolePos + 1);
                                    if (roleEndPos != std::string::npos) {
                                        role = detailObj.substr(rolePos + 1, roleEndPos - rolePos - 1);
                                    }
                                }
                            }
                        }
                        
                        // Extract content
                        std::string content;
                        size_t contentPos = detailObj.find("\"Content\"");
                        if (contentPos != std::string::npos) {
                            // Find the colon after "Content"
                            size_t colonPos = detailObj.find(":", contentPos);
                            if (colonPos != std::string::npos) {
                                // Find the opening quote after the colon
                                contentPos = detailObj.find("\"", colonPos);
                                if (contentPos != std::string::npos) {
                                    size_t contentEndPos = detailObj.find("\"", contentPos + 1);
                                    if (contentEndPos != std::string::npos) {
                                        content = detailObj.substr(contentPos + 1, contentEndPos - contentPos - 1);
                                    }
                                }
                            }
                        }
                        
                        // Extract processed flag
                        bool processed = false;
                        size_t processedPos = detailObj.find("\"Processed\"");
                        if (processedPos != std::string::npos) {
                            // Find the colon after "Processed"
                            size_t colonPos = detailObj.find(":", processedPos);
                            if (colonPos != std::string::npos) {
                                // Check if the value is true
                                size_t valuePos = colonPos + 1;
                                // Skip whitespace
                                while (valuePos < detailObj.length() &&
                                       (detailObj[valuePos] == ' ' || detailObj[valuePos] == '\t')) {
                                    valuePos++;
                                }
                                
                                // Check for true value
                                if (detailObj.compare(valuePos, 4, "true") == 0) {
                                    processed = true;
                                }
                            }
                        }
                        
                        // Add message to the list
                        if (!role.empty() && !content.empty()) {
                            ChatMessage msg;
                            msg.role = role;
                            msg.content = content;
                            messages.push_back(msg);
                        }
                        
                        pos = endPos + 1;
                    }
                }
            }
        } catch (const std::exception& e) {
            std::string errorMsg = "Error parsing chat info JSON: ";
            errorMsg += e.what();
            
            // Format error response as JSON
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        // Check if we have the required fields
        if (providerName.empty()) {
            std::string errorMsg = "Provider name is required";
            
            // Format error response as JSON
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        if (modelName.empty()) {
            std::string errorMsg = "Model name is required";
            
            // Format error response as JSON
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        if (messages.empty()) {
            std::string errorMsg = "No messages found in chat detail";
            
            // Format error response as JSON
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        std::cout << "Provider name: " << providerName << std::endl;
        std::cout << "API key length: " << apiKey.length() << std::endl;
        std::cout << "API endpoint: " << apiEndpoint << std::endl;
        std::cout << "Model name: " << modelName << std::endl;
        std::cout << "System content: " << systemContent << std::endl;
        std::cout << "Number of messages: " << messages.size() << std::endl;
        
        // Create the appropriate provider using the factory
        Provider* provider = ProviderFactory::createProvider(providerName);
        if (!provider) {
            std::string errorMsg = "Unsupported provider type: " + providerName;
            
            // Format error response as JSON
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        // Set the provider info
        ProviderInfo providerInfo;
        providerInfo.name = providerName;
        providerInfo.apiKey = apiKey;
        providerInfo.apiEndpoint = apiEndpoint;
        providerInfo.guid = Utils::generateGUID(); // Generate a temporary GUID
        
        provider->setProviderInfo(providerInfo);
        
        // Format messages for the provider
        std::vector<ChatMessage> formattedMessages;
        
        // Add system message if present
        if (!systemContent.empty()) {
            ChatMessage systemMsg;
            systemMsg.role = "system";
            systemMsg.content = systemContent;
            formattedMessages.push_back(systemMsg);
        }
        
        // Add all messages from chat details
        for (const auto& msg : messages) {
            formattedMessages.push_back(msg);
        }
        
        // Send message to provider
        std::string response;
        try {
            std::cout << "Using model: " << modelName << std::endl;
            response = provider->sendMessage(modelName, formattedMessages);
        } catch (const std::exception& e) {
            delete provider;
            
            // Format error response as JSON
            std::string errorMsg = e.what();
            std::stringstream jsonStream;
            jsonStream << "{";
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
            jsonStream << "}";
            
            std::string jsonString = jsonStream.str();
            return createContentResponse(jsonString);
        }
        
        // Clean up
        delete provider;
        
        // Generate a subject/headline from the response
        std::string subject = "Response to your question";
        
        // Try to extract a subject from the first few words of the response
        if (!response.empty()) {
            size_t firstPeriod = response.find('.');
            size_t firstNewline = response.find('\n');
            
            // Handle case where one or both are not found
            size_t endPos;
            if (firstPeriod == std::string::npos && firstNewline == std::string::npos) {
                endPos = std::string::npos;
            } else if (firstPeriod == std::string::npos) {
                endPos = firstNewline;
            } else if (firstNewline == std::string::npos) {
                endPos = firstPeriod;
            } else {
                endPos = (firstPeriod < firstNewline) ? firstPeriod : firstNewline;
            }
            
            if (endPos != std::string::npos && endPos < 100) {
                // Use the first sentence as the subject
                subject = response.substr(0, endPos);
                
                // Truncate if too long
                if (subject.length() > 50) {
                    subject = subject.substr(0, 47) + "...";
                }
            } else {
                // Use the first 50 characters
                size_t maxLength = 50;
                if (response.length() > maxLength) {
                    subject = response.substr(0, maxLength) + "...";
                } else {
                    subject = response.substr(0, response.length());
                }
            }
        }
        
        // Check if the response starts with "Error: "
        bool isError = (response.substr(0, 7) == "Error: ");
        std::string errorMessage = isError ? response.substr(7) : "";
        
        // Format the response as JSON
        std::stringstream jsonStream;
        jsonStream << "{";
        
        if (isError) {
            jsonStream << "\"Result\":\"Fail\",";
            jsonStream << "\"Error\":\"" << escapeJsonString(errorMessage) << "\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"" << escapeJsonString(response) << "\",";
            jsonStream << "\"Subject\":\"Error\"";
        } else {
            jsonStream << "\"Result\":\"Success\",";
            jsonStream << "\"Error\":\"\",";
            jsonStream << "\"Role\":\"assistant\",";
            jsonStream << "\"Content\":\"" << escapeJsonString(response) << "\",";
            jsonStream << "\"Subject\":\"" << escapeJsonString(subject) << "\"";
        }
        
        jsonStream << "}";
        
        std::string jsonString = jsonStream.str();
        std::cout << "JSON response length: " << jsonString.length() << std::endl;
        
        // Return the JSON response
        return createContentResponse(jsonString);
    } catch (const std::exception& e) {
        std::string errorMsg = "Unexpected error: ";
        errorMsg += e.what();
        
        // Format error response as JSON
        std::stringstream jsonStream;
        jsonStream << "{";
        jsonStream << "\"Result\":\"Fail\",";
        jsonStream << "\"Error\":\"" << escapeJsonString(errorMsg) << "\",";
        jsonStream << "\"Role\":\"assistant\",";
        jsonStream << "\"Content\":\"Error: " << escapeJsonString(errorMsg) << "\",";
        jsonStream << "\"Subject\":\"Error\"";
        jsonStream << "}";
        
        std::string jsonString = jsonStream.str();
        return createContentResponse(jsonString);
    }
}