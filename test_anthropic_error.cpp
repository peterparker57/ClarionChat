#include "ClarionChat.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Testing SendChatMessageJson function with invalid API key..." << std::endl;
    
    // Create a sample JSON input with invalid API key
    const char* chatInfoJson = R"({
	"Provider" : {
		"name" : "Anthropic",
		"api_key" : "invalid_api_key",
		"api_endpoint" : "https://api.anthropic.com/v1/"
	},
	"aiChatHeader" : {
		"Description" : "New chat",
		"SystemContent" : "You are a friendly AI assistant, eager to help with accurate responses from a variety of questions.",
		"Provider" : "Anthropic",
		"Model" : "claude-3-5-haiku-20241022",
		"LastPosition" : 1
	},
	"aiChatDetail" : [
		{
			"Position" : 1,
			"Role" : "user",
			"Content" : "what is the longest sausage ever made",
			"Processed" : false
		}
	]
})";
    
    // Call the function
    const char* result = SendChatMessageJson(chatInfoJson);
    
    // Print the result
    std::cout << "Result: " << (result ? result : "NULL") << std::endl;
    
    return 0;
}