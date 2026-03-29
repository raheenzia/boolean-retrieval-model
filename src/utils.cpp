#include "../include/utils.h"

string toLower(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);  //convert each char
    return result;
}

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        if (token.empty()) continue;
        
        string current;
        for (char c : token) {
            //split on punc too , many cases
            if (c == '-' || c == '.' || c==',' || c==':' || c==';' || c=='!' || c=='?' || c=='\"' || c=='\'' || c=='(' || c==')' || c=='[' || c==']' || c=='{' || c=='}') {
                 if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                 }
            } else {
                current += c;
            }
        }
        if (!current.empty()) tokens.push_back(current);
    }
    return tokens;
}

string trim(const string& str) {
    const string whitespace = " \t\n\r";
    const string punc = ".,;:!?\"'()[]{}";   //for run,
    
    const string unwanted = whitespace + punc;
    
    const auto start = str.find_first_not_of(unwanted); 
    if (start == string::npos) return "";
    const auto end = str.find_last_not_of(unwanted); 
    return str.substr(start, end - start + 1);
}

string trimQuery(const string& str) {
    const string whitespace = " \t\n\r";
    const string punc = ".,;:!?\"'()[]{}";   //for run,
    
    const string unwanted = whitespace + punc;
    
    const auto start = str.find_first_not_of(unwanted); 
    if (start == string::npos) return "";
    const auto end = str.find_last_not_of(unwanted); 
    return str.substr(start, end - start + 1);
}

vector<string> splitQuery(const string& str) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, ' ')) {
        if (token.empty()) continue;
        
        string current;
        // bool skipRest = false;
        for (char c : token) {
            if (c == '(' || c == ')') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
                tokens.push_back(string(1, c));  // keep paren as own token
            }
            else if (c == '-' || c == '_' || c==',') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
                break;  //discard bs keep 1st part
            } else {
                current += c;
            }
        }
        if (!current.empty()) tokens.push_back(current);
 
    }
    return tokens;
}