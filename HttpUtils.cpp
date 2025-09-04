#include "HttpUtils.h"
#include <iostream>
#include <sstream>
#include <codecvt>
#include <locale>

#pragma comment(lib, "winhttp.lib")

namespace HttpUtils {
    
    std::wstring StringToWideString(const std::string& str) {
        if (str.empty()) return std::wstring();
        int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
        std::wstring wstrTo(size_needed, 0);
        MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
        return wstrTo;
    }
    
    bool ParseUrl(const std::string& url, std::wstring& hostname, std::wstring& path, INTERNET_PORT& port, bool& isSecure) {
        URL_COMPONENTS urlComp;
        
        // Initialize the URL_COMPONENTS structure
        ZeroMemory(&urlComp, sizeof(urlComp));
        urlComp.dwStructSize = sizeof(urlComp);
        
        // Set required component lengths to non-zero
        // so that they are cracked
        urlComp.dwSchemeLength    = (DWORD)-1;
        urlComp.dwHostNameLength  = (DWORD)-1;
        urlComp.dwUrlPathLength   = (DWORD)-1;
        urlComp.dwExtraInfoLength = (DWORD)-1;
        
        std::wstring wideUrl = StringToWideString(url);
        
        // Crack the URL
        if (!WinHttpCrackUrl(wideUrl.c_str(), (DWORD)wideUrl.length(), 0, &urlComp)) {
            return false;
        }
        
        // Extract the components
        hostname = std::wstring(urlComp.lpszHostName, urlComp.dwHostNameLength);
        path = std::wstring(urlComp.lpszUrlPath, urlComp.dwUrlPathLength);
        if (urlComp.lpszExtraInfo) {
            path += std::wstring(urlComp.lpszExtraInfo, urlComp.dwExtraInfoLength);
        }
        port = urlComp.nPort;
        
        // Check if the URL is secure (https)
        std::wstring scheme(urlComp.lpszScheme, urlComp.dwSchemeLength);
        isSecure = (scheme == L"https");
        
        return true;
    }
    
    HttpResponse Get(const std::string& url, const std::map<std::string, std::string>& headers) {
        HttpResponse response;
        
        // Parse the URL
        std::wstring hostname, path;
        INTERNET_PORT port;
        bool isSecure;
        
        if (!ParseUrl(url, hostname, path, port, isSecure)) {
            response.error = "Failed to parse URL";
            response.statusCode = 0;
            return response;
        }
        
        // Initialize WinHTTP
        HINTERNET hSession = WinHttpOpen(
            L"ClarionChat/1.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME,
            WINHTTP_NO_PROXY_BYPASS,
            0);
        
        if (!hSession) {
            response.error = "Failed to initialize WinHTTP";
            response.statusCode = 0;
            return response;
        }
        
        // Connect to the server
        HINTERNET hConnect = WinHttpConnect(
            hSession,
            hostname.c_str(),
            port,
            0);
        
        if (!hConnect) {
            WinHttpCloseHandle(hSession);
            response.error = "Failed to connect to server";
            response.statusCode = 0;
            return response;
        }
        
        // Create the request
        HINTERNET hRequest = WinHttpOpenRequest(
            hConnect,
            L"GET",
            path.c_str(),
            NULL,
            WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES,
            isSecure ? WINHTTP_FLAG_SECURE : 0);
        
        if (!hRequest) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to create request";
            response.statusCode = 0;
            return response;
        }
        
        // Add headers
        for (const auto& header : headers) {
            std::wstring headerString = StringToWideString(header.first + ": " + header.second);
            WinHttpAddRequestHeaders(
                hRequest,
                headerString.c_str(),
                (DWORD)headerString.length(),
                WINHTTP_ADDREQ_FLAG_ADD);
        }
        
        // Send the request
        if (!WinHttpSendRequest(
            hRequest,
            WINHTTP_NO_ADDITIONAL_HEADERS,
            0,
            WINHTTP_NO_REQUEST_DATA,
            0,
            0,
            0)) {
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to send request";
            response.statusCode = 0;
            return response;
        }
        
        // Receive the response
        if (!WinHttpReceiveResponse(hRequest, NULL)) {
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to receive response";
            response.statusCode = 0;
            return response;
        }
        
        // Get the status code
        DWORD statusCode = 0;
        DWORD statusCodeSize = sizeof(statusCode);
        WinHttpQueryHeaders(
            hRequest,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX,
            &statusCode,
            &statusCodeSize,
            WINHTTP_NO_HEADER_INDEX);
        
        response.statusCode = statusCode;
        
        // Read the response data
        DWORD bytesAvailable = 0;
        DWORD bytesRead = 0;
        std::string responseData;
        
        do {
            bytesAvailable = 0;
            if (!WinHttpQueryDataAvailable(hRequest, &bytesAvailable)) {
                response.error = "Error in WinHttpQueryDataAvailable";
                break;
            }
            
            if (bytesAvailable == 0) {
                break;
            }
            
            char* buffer = new char[bytesAvailable + 1];
            ZeroMemory(buffer, bytesAvailable + 1);
            
            if (!WinHttpReadData(hRequest, buffer, bytesAvailable, &bytesRead)) {
                delete[] buffer;
                response.error = "Error in WinHttpReadData";
                break;
            }
            
            responseData.append(buffer, bytesRead);
            delete[] buffer;
        } while (bytesAvailable > 0);
        
        response.body = responseData;
        
        // Clean up
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        
        return response;
    }
    
    HttpResponse Post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers) {
        HttpResponse response;
        
        // Parse the URL
        std::wstring hostname, path;
        INTERNET_PORT port;
        bool isSecure;
        
        if (!ParseUrl(url, hostname, path, port, isSecure)) {
            response.error = "Failed to parse URL";
            response.statusCode = 0;
            return response;
        }
        
        // Initialize WinHTTP
        HINTERNET hSession = WinHttpOpen(
            L"ClarionChat/1.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME,
            WINHTTP_NO_PROXY_BYPASS,
            0);
        
        if (!hSession) {
            response.error = "Failed to initialize WinHTTP";
            response.statusCode = 0;
            return response;
        }
        
        // Connect to the server
        HINTERNET hConnect = WinHttpConnect(
            hSession,
            hostname.c_str(),
            port,
            0);
        
        if (!hConnect) {
            WinHttpCloseHandle(hSession);
            response.error = "Failed to connect to server";
            response.statusCode = 0;
            return response;
        }
        
        // Create the request
        HINTERNET hRequest = WinHttpOpenRequest(
            hConnect,
            L"POST",
            path.c_str(),
            NULL,
            WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES,
            isSecure ? WINHTTP_FLAG_SECURE : 0);
        
        if (!hRequest) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to create request";
            response.statusCode = 0;
            return response;
        }
        
        // Add headers
        for (const auto& header : headers) {
            std::wstring headerString = StringToWideString(header.first + ": " + header.second);
            WinHttpAddRequestHeaders(
                hRequest,
                headerString.c_str(),
                (DWORD)headerString.length(),
                WINHTTP_ADDREQ_FLAG_ADD);
        }
        
        // Send the request with the body
        if (!WinHttpSendRequest(
            hRequest,
            WINHTTP_NO_ADDITIONAL_HEADERS,
            0,
            (LPVOID)body.c_str(),
            (DWORD)body.length(),
            (DWORD)body.length(),
            0)) {
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to send request";
            response.statusCode = 0;
            return response;
        }
        
        // Receive the response
        if (!WinHttpReceiveResponse(hRequest, NULL)) {
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            response.error = "Failed to receive response";
            response.statusCode = 0;
            return response;
        }
        
        // Get the status code
        DWORD statusCode = 0;
        DWORD statusCodeSize = sizeof(statusCode);
        WinHttpQueryHeaders(
            hRequest,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX,
            &statusCode,
            &statusCodeSize,
            WINHTTP_NO_HEADER_INDEX);
        
        response.statusCode = statusCode;
        
        // Read the response data
        DWORD bytesAvailable = 0;
        DWORD bytesRead = 0;
        std::string responseData;
        
        do {
            bytesAvailable = 0;
            if (!WinHttpQueryDataAvailable(hRequest, &bytesAvailable)) {
                response.error = "Error in WinHttpQueryDataAvailable";
                break;
            }
            
            if (bytesAvailable == 0) {
                break;
            }
            
            char* buffer = new char[bytesAvailable + 1];
            ZeroMemory(buffer, bytesAvailable + 1);
            
            if (!WinHttpReadData(hRequest, buffer, bytesAvailable, &bytesRead)) {
                delete[] buffer;
                response.error = "Error in WinHttpReadData";
                break;
            }
            
            responseData.append(buffer, bytesRead);
            delete[] buffer;
        } while (bytesAvailable > 0);
        
        response.body = responseData;
        
        // Clean up
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        
        return response;
    }
}