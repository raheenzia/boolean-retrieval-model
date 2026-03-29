#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <string>
#include <vector>
#include <set>
#include "utils.h"
#include "porterStemmer.h"

using namespace std;

class preProcessor {
public:
    preProcessor(const set<string>& stopwords);
    vector<pair<string, int>> process(const string& text);
    string stem(const string& word) const;

private:
    set<string> stopwords;
    PorterStemmer stemmer;
};

#endif