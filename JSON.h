#pragma once

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <stdexcept>
#include <sstream>
#include <iomanip> // For std::setw and std::setfill

namespace nlohmann {
    class json {
    public:
        using value_type = std::variant<std::nullptr_t, bool, int, double, std::string, 
                                        std::vector<json>, std::map<std::string, json>>;
        
        // Constructors
        json() : value(nullptr) {}
        json(std::nullptr_t) : value(nullptr) {}
        json(bool v) : value(v) {}
        json(int v) : value(v) {}
        json(double v) : value(v) {}
        json(const std::string& v) : value(v) {}
        json(const char* v) : value(std::string(v)) {}
        json(const std::vector<json>& v) : value(v) {}
        json(const std::map<std::string, json>& v) : value(v) {}
        
        // Array operations
        static json array() {
            return json(std::vector<json>());
        }
        
        void push_back(const json& j) {
            if (!is_array()) {
                value = std::vector<json>();
            }
            std::get<std::vector<json>>(value).push_back(j);
        }
        
        // Object operations
        static json object() {
            return json(std::map<std::string, json>());
        }
        
        json& operator[](const std::string& key) {
            if (!is_object()) {
                value = std::map<std::string, json>();
            }
            return std::get<std::map<std::string, json>>(value)[key];
        }
        
        // Type checks
        bool is_null() const { return std::holds_alternative<std::nullptr_t>(value); }
        bool is_boolean() const { return std::holds_alternative<bool>(value); }
        bool is_number() const { return std::holds_alternative<int>(value) || std::holds_alternative<double>(value); }
        bool is_string() const { return std::holds_alternative<std::string>(value); }
        bool is_array() const { return std::holds_alternative<std::vector<json>>(value); }
        bool is_object() const { return std::holds_alternative<std::map<std::string, json>>(value); }
        
        // Value getters
        template<typename T>
        T get() const {
            if constexpr (std::is_same_v<T, std::string>) {
                if (!is_string()) throw std::runtime_error("not a string");
                return std::get<std::string>(value);
            } else if constexpr (std::is_same_v<T, bool>) {
                if (!is_boolean()) throw std::runtime_error("not a boolean");
                return std::get<bool>(value);
            } else if constexpr (std::is_same_v<T, int>) {
                if (std::holds_alternative<int>(value)) return std::get<int>(value);
                if (std::holds_alternative<double>(value)) return static_cast<int>(std::get<double>(value));
                throw std::runtime_error("not a number");
            } else if constexpr (std::is_same_v<T, double>) {
                if (std::holds_alternative<double>(value)) return std::get<double>(value);
                if (std::holds_alternative<int>(value)) return static_cast<double>(std::get<int>(value));
                throw std::runtime_error("not a number");
            } else {
                throw std::runtime_error("unsupported type");
            }
        }
        
        // Contains check
        bool contains(const std::string& key) const {
            if (!is_object()) return false;
            const auto& obj = std::get<std::map<std::string, json>>(value);
            return obj.find(key) != obj.end();
        }
        
        // Serialization
        std::string dump() const {
            std::ostringstream ss;
            dump(ss);
            return ss.str();
        }
        
    private:
        value_type value;
        
        void dump(std::ostringstream& ss) const {
            if (is_null()) {
                ss << "null";
            } else if (is_boolean()) {
                ss << (std::get<bool>(value) ? "true" : "false");
            } else if (std::holds_alternative<int>(value)) {
                ss << std::get<int>(value);
            } else if (std::holds_alternative<double>(value)) {
                ss << std::get<double>(value);
            } else if (is_string()) {
                ss << "\"" << escape_string(std::get<std::string>(value)) << "\"";
            } else if (is_array()) {
                ss << "[";
                const auto& arr = std::get<std::vector<json>>(value);
                for (size_t i = 0; i < arr.size(); ++i) {
                    if (i > 0) ss << ",";
                    arr[i].dump(ss);
                }
                ss << "]";
            } else if (is_object()) {
                ss << "{";
                const auto& obj = std::get<std::map<std::string, json>>(value);
                size_t i = 0;
                for (const auto& [k, v] : obj) {
                    if (i++ > 0) ss << ",";
                    ss << "\"" << escape_string(k) << "\":";
                    v.dump(ss);
                }
                ss << "}";
            }
        }
        
        std::string escape_string(const std::string& s) const {
            std::ostringstream ss;
            for (char c : s) {
                switch (c) {
                    case '\"': ss << "\\\""; break;
                    case '\\': ss << "\\\\"; break;
                    case '\b': ss << "\\b"; break;
                    case '\f': ss << "\\f"; break;
                    case '\n': ss << "\\n"; break;
                    case '\r': ss << "\\r"; break;
                    case '\t': ss << "\\t"; break;
                    default:
                        if (c >= 0 && c < 32) {
                            ss << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c);
                        } else {
                            ss << c;
                        }
                }
            }
            return ss.str();
        }
        
    public:
        // JSON parsing
        static json parse(const std::string& s) {
            size_t pos = 0;
            return parse_value(s, pos);
        }
        
    private:
        static json parse_value(const std::string& s, size_t& pos) {
            skip_whitespace(s, pos);
            
            if (pos >= s.length()) {
                throw std::runtime_error("unexpected end of input");
            }
            
            char c = s[pos];
            
            if (c == 'n') {
                if (s.substr(pos, 4) == "null") {
                    pos += 4;
                    return json(nullptr);
                }
                throw std::runtime_error("invalid literal");
            } else if (c == 't') {
                if (s.substr(pos, 4) == "true") {
                    pos += 4;
                    return json(true);
                }
                throw std::runtime_error("invalid literal");
            } else if (c == 'f') {
                if (s.substr(pos, 5) == "false") {
                    pos += 5;
                    return json(false);
                }
                throw std::runtime_error("invalid literal");
            } else if (c == '"') {
                return json(parse_string(s, pos));
            } else if (c == '[') {
                return parse_array(s, pos);
            } else if (c == '{') {
                return parse_object(s, pos);
            } else if (c == '-' || (c >= '0' && c <= '9')) {
                return parse_number(s, pos);
            }
            
            throw std::runtime_error("unexpected character");
        }
        
        static void skip_whitespace(const std::string& s, size_t& pos) {
            while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                ++pos;
            }
        }
        
        static std::string parse_string(const std::string& s, size_t& pos) {
            std::string result;
            ++pos; // Skip opening quote
            
            while (pos < s.length() && s[pos] != '"') {
                if (s[pos] == '\\' && pos + 1 < s.length()) {
                    ++pos;
                    switch (s[pos]) {
                        case '"': result += '"'; break;
                        case '\\': result += '\\'; break;
                        case '/': result += '/'; break;
                        case 'b': result += '\b'; break;
                        case 'f': result += '\f'; break;
                        case 'n': result += '\n'; break;
                        case 'r': result += '\r'; break;
                        case 't': result += '\t'; break;
                        default: result += s[pos];
                    }
                } else {
                    result += s[pos];
                }
                ++pos;
            }
            
            if (pos >= s.length()) {
                throw std::runtime_error("unterminated string");
            }
            
            ++pos; // Skip closing quote
            return result;
        }
        
        static json parse_array(const std::string& s, size_t& pos) {
            json arr = json::array();
            ++pos; // Skip opening bracket
            
            skip_whitespace(s, pos);
            if (pos < s.length() && s[pos] == ']') {
                ++pos;
                return arr;
            }
            
            while (true) {
                arr.push_back(parse_value(s, pos));
                
                skip_whitespace(s, pos);
                if (pos >= s.length()) {
                    throw std::runtime_error("unterminated array");
                }
                
                if (s[pos] == ']') {
                    ++pos;
                    break;
                }
                
                if (s[pos] != ',') {
                    throw std::runtime_error("expected ',' or ']'");
                }
                
                ++pos;
                skip_whitespace(s, pos);
            }
            
            return arr;
        }
        
        static json parse_object(const std::string& s, size_t& pos) {
            json obj = json::object();
            ++pos; // Skip opening brace
            
            skip_whitespace(s, pos);
            if (pos < s.length() && s[pos] == '}') {
                ++pos;
                return obj;
            }
            
            while (true) {
                skip_whitespace(s, pos);
                
                if (pos >= s.length() || s[pos] != '"') {
                    throw std::runtime_error("expected string key");
                }
                
                std::string key = parse_string(s, pos);
                
                skip_whitespace(s, pos);
                if (pos >= s.length() || s[pos] != ':') {
                    throw std::runtime_error("expected ':'");
                }
                
                ++pos;
                obj[key] = parse_value(s, pos);
                
                skip_whitespace(s, pos);
                if (pos >= s.length()) {
                    throw std::runtime_error("unterminated object");
                }
                
                if (s[pos] == '}') {
                    ++pos;
                    break;
                }
                
                if (s[pos] != ',') {
                    throw std::runtime_error("expected ',' or '}'");
                }
                
                ++pos;
            }
            
            return obj;
        }
        
        static json parse_number(const std::string& s, size_t& pos) {
            size_t start = pos;
            bool is_float = false;
            
            // Handle sign
            if (s[pos] == '-') {
                ++pos;
            }
            
            // Handle integer part
            while (pos < s.length() && s[pos] >= '0' && s[pos] <= '9') {
                ++pos;
            }
            
            // Handle decimal part
            if (pos < s.length() && s[pos] == '.') {
                is_float = true;
                ++pos;
                while (pos < s.length() && s[pos] >= '0' && s[pos] <= '9') {
                    ++pos;
                }
            }
            
            // Handle exponent
            if (pos < s.length() && (s[pos] == 'e' || s[pos] == 'E')) {
                is_float = true;
                ++pos;
                if (pos < s.length() && (s[pos] == '+' || s[pos] == '-')) {
                    ++pos;
                }
                while (pos < s.length() && s[pos] >= '0' && s[pos] <= '9') {
                    ++pos;
                }
            }
            
            std::string num_str = s.substr(start, pos - start);
            if (is_float) {
                return json(std::stod(num_str));
            } else {
                return json(std::stoi(num_str));
            }
        }
    };
}