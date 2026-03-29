#include "../include/preProcessor.h"
#include "../include/utils.h"


preProcessor::preProcessor(const set<string>& stopwords) : stopwords(stopwords) {}

vector<pair<string, int>> preProcessor::process(const string& text) {
    vector<pair<string, int>> result;
    string lower = toLower(text);
    vector<string> tokens = split(lower, ' ');

    int origPos = 0;  //with stopwords

    for (auto& token : tokens) {
        string trimmed = trim(token);
        if (trimmed.empty()) continue;

        if (!stopwords.count(trimmed))
            result.push_back({stem(trimmed),origPos});
        origPos++;
    }
    return result;
}

string preProcessor::stem(const string& word)const {
    return PorterStemmer::stem(word);
}