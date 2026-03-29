#ifndef FILELOADER_H
#define FILELOADER_H

#include <string>
#include <unordered_map>
#include <set>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

class fileLoader {
public:
    unordered_map<int, string> loadDocuments(const string& folderPath);
    set<string> loadStopwords(const string& filePath);
};

#endif