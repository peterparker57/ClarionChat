#include "ClarionChat.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Testing SendChatMessageJson function with OpenAI..." << std::endl;
    
    // Create a sample JSON input with real API key
    const char* chatInfoJson = R"({
	"Provider" : {
		"name" : "OpenAI",
		"api_key" : "YOUR_OPENAI_API_KEY_HERE",
		"api_endpoint" : "https://api.openai.com/v1/"
	},
	"aiChatHeader" : {
		"Description" : "New chat",
		"SystemContent" : "You are a friendly AI assistant, eager to help with accurate responses from a variety of questions.",
		"Provider" : "OpenAI",
		"Model" : "gpt-4o",
		"LastPosition" : 2
	},
	"aiChatDetail" : [
		{
			"Position" : 1,
			"Role" : "user",
			"Content" : "What is the capital of Spain",
			"Processed" : false
		},
		{
			"Position" : 2,
			"Role" : "user",
			"Content" : "what is the capital of Holland",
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