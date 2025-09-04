#include "ClarionChat.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Testing SendChatMessageJson function with Ollama..." << std::endl;
    
    // Create a sample JSON input for Ollama
    const char* chatInfoJson = R"({
	"Provider" : {
		"name" : "Ollama",
		"api_key" : "",
		"api_endpoint" : "http://localhost:11434"
	},
	"aiChatHeader" : {
		"Description" : "New chat",
		"SystemContent" : "You are a friendly AI assistant, eager to help with accurate responses from a variety of questions.",
		"Provider" : "Ollama",
		"Model" : "mistral:latest",
		"LastPosition" : 1
	},
	"aiChatDetail" : [
		{
			"Position" : 1,
			"Role" : "user",
			"Content" : "A bookstore sells hardcover books for $18 and paperback books for $12. One day, the store sold a total of 40 books and made $624 in revenue.\n\nHow many hardcover books and how many paperback books were sold?",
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