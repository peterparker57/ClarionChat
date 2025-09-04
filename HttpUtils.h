#pragma once

#include <string>
#include <map>
#include <windows.h>
#include <winhttp.h>

/**
 * Utility class for making HTTP requests using WinHTTP.
 */
namespace HttpUtils {
    /**
     * Structure to hold HTTP response data.
     */
    struct HttpResponse {
        int statusCode;
        std::string body;
        std::string error;
        int promptTokens = 0;
        int completionTokens = 0;
        int totalTokens = 0;
        double cost = 0.0;
    };
    
    /**
     * Makes an HTTP GET request.
     *
     * @param url The URL to send the request to
     * @param headers Map of headers to include in the request
     * @return HttpResponse structure containing the response data
     */
    HttpResponse Get(const std::string& url, const std::map<std::string, std::string>& headers);
    
    /**
     * Makes an HTTP POST request.
     *
     * @param url The URL to send the request to
     * @param body The body of the POST request
     * @param headers Map of headers to include in the request
     * @return HttpResponse structure containing the response data
     */
    HttpResponse Post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers);
    
    /**
     * Parses a URL into its components.
     *
     * @param url The URL to parse
     * @param hostname Output parameter for the hostname
     * @param path Output parameter for the path
     * @param port Output parameter for the port
     * @param isSecure Output parameter indicating if the URL is secure (https)
     * @return true if parsing was successful, false otherwise
     */
    bool ParseUrl(const std::string& url, std::wstring& hostname, std::wstring& path, INTERNET_PORT& port, bool& isSecure);
    
    /**
     * Converts a string to a wide string.
     *
     * @param str The string to convert
     * @return The converted wide string
     */
    std::wstring StringToWideString(const std::string& str);
}