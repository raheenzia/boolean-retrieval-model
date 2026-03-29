#ifndef PORTER_STEMMER_H
#define PORTER_STEMMER_H

#include <string>

using namespace std;

class PorterStemmer {
public:
    static string stem(const string& word);
};

#endif