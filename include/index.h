#ifndef INDEX_H
#define INDEX_H

#include <string>
#include <unordered_map>
#include <set>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>


using namespace std;

class index {
public:
    unordered_map<string, set<int>> invertedIndex;
    unordered_map<string, unordered_map<int, vector<int>>> positionalIndex;

    void build(const unordered_map<int, vector<pair<string, int>>>& docs);

    set<int> getDocs(const string& term) const;
    unordered_map<int, vector<int>> getPositions(const string& term) const;

    bool saveInvertedIndex(const string& filename) const;
    bool savePositionalIndex(const string& filename) const;
    bool loadInvertedIndex(const string& filename);
    bool loadPositionalIndex(const string& filename);
    bool indexFilesExist(const string& invertedFile, const string& positionalFile) const;
};

#endif