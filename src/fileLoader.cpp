#include "../include/fileLoader.h"

unordered_map<int, string> fileLoader::loadDocuments(const string& folderPath) {
    unordered_map<int, string> docs;
    int docID = 0;

    for (int i = 0; i < 56; i++) {
        string filename = folderPath + "/speech_" + to_string(i) + ".txt";
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: could not open file " << filename << endl;
            continue;
        }

        stringstream buffer;
        buffer << file.rdbuf();
        docs[docID] = buffer.str();
        docID++;
    }

    return docs;
}


set<string> fileLoader::loadStopwords(const string& filePath) {
    set<string> stopwords;
    ifstream file(filePath);
    string word;
    while (file >> word) stopwords.insert(word);
    return stopwords;
}