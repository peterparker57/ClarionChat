#include "ClarionChat.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Testing SendChatMessageJson function..." << std::endl;
    
    // Create a sample JSON input
    const char* chatInfoJson = R"({
  "Provider": {
    "name": "OpenAI",
    "api_key": "sk-your_openai_api_key_here",
    "api_endpoint": "https://api.openai.com/v1/"
  },
  "aiChatHeader": {
    "Description": "Chat session about travel tips in Japan",
    "SystemContent": "You are a helpful assistant specialized in travel advice.",
    "Provider": "OpenAI",
    "Model": "gpt-4",
    "LastPosition": 3
  },
  "aiChatDetail": [
    {
      "Position": 1,
      "Role": "user",
      "Content": "What's the best time to visit Japan?",
      "Processed": true
    },
    {
      "Position": 2,
      "Role": "assistant",
      "Content": "The best times are spring (March to May) for cherry blossoms and autumn (September to November) for fall colors.",
      "Processed": true
    },
    {
      "Position": 3,
      "Role": "user",
      "Content": "Got it! What are some must-see places?",
      "Processed": false
    }
  ]
})";
    
    // Call the function
    const char* result = SendChatMessageJson(chatInfoJson);
    
    // Print the result
    std::cout << "Result: " << (result ? result : "NULL") << std::endl;
    
    return 0;
}