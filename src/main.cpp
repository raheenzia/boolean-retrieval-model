#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include "../include/fileLoader.h"
#include "../include/preProcessor.h"
#include "../include/index.h"
#include "../include/queryProcessor.h"

using namespace std;

int main() {
    //load stopwrd
    fileLoader loader;
    set<string> stopwords = loader.loadStopwords("data/Stopword-List.txt");
    
    cout << "Loaded " << stopwords.size() << " stopwords.." << endl;

    preProcessor pp(stopwords);

    //load doc via fileLoader
    string folderPath = "data/Trump Speechs";
    unordered_map<int, string> rawDocs = loader.loadDocuments(folderPath);
    
    cout << "Loaded " << rawDocs.size() << " documents.." << endl;

    //preprocess all docs
    unordered_map<int, vector<pair<string, int>>> docs;
    for (const auto& [docID, text] : rawDocs) {
        docs[docID] = pp.process(text);
    }
    
    cout << "Preprocessed all documents." << endl;

    string iiFile = "indexes/inverted_index.txt";
    string piFile = "indexes/positional_index.txt";

    //build/load indexes
    index idx;
    if (idx.indexFilesExist(iiFile, piFile)) {
        cout << "Loading existing indexes.." << endl;
        idx.loadInvertedIndex(iiFile);
        idx.loadPositionalIndex(piFile);
    } else {
        cout << "Building new indexes.." << endl;
        idx.build(docs);
        cout << "Built inverted index with " << idx.invertedIndex.size() << " unique terms." << endl;
        cout << "Built positional index with " << idx.positionalIndex.size() << " unique terms." << endl;
        cout << "Saving indexes.." << endl;
        idx.saveInvertedIndex(iiFile);
        idx.savePositionalIndex(piFile);
    }
    

    //setup query processor ---
    queryProcessor qp(idx, pp, rawDocs.size());

    //qery loop
    cout << "\n========================================" << endl;
    cout << "        Boolean Retrieval Model" << endl;
    cout << "========================================" << endl;
    cout << " - Boolean queries: use AND, OR, NOT " << endl;
    cout << " - Phrase queries: use double quotes \"\" " << endl;
    cout << " - Proximity queries: use /k " << endl;
    cout << "\n         Type 'exit' to quit." << endl;
    cout << "========================================\n" << endl;
    
    string query;
    // cout << "stem('long-run') = " << pp.stem("long-run") << endl;
    // cout << "stem('running') = " << pp.stem("running") << endl;
    // cout << "stem('wanted') = " << pp.stem("wanted") << endl;
    // cout << "stem('plane') = " << pp.stem("plane") << endl;
    // cout << "stem('planes') = " << pp.stem("planes") << endl;
    // cout << "stem('plan') = " << pp.stem("plan") << endl;


    while (true) {
        cout << "Query> ";
        getline(cin, query);

        if (query == "exit") break;
        if (query.empty()) {
            cout << "Please enter a query." << endl;
            continue;
        }

        set<int> results;

        if (query.find('/') != string::npos) {
            //proximity
            cout << "Processing as proximity query.." << endl;
            results = qp.processProximityQuery(query);
        } else {
            //boolean also hrase
            cout << "Processing as boolean query.." << endl;
            results = qp.processBooleanQuery(query);
        }

        if (results.empty()) {
            cout << "No documents found." << endl;
        } else {
            cout << "Found " << results.size() << " documents: ";
            for (int docID : results) {
                cout << docID << " ";
            }
            cout << endl <<endl;
        }
    }

    cout << "\nExiting.... bye!" << endl;
    return 0;
}