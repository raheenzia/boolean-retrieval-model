#include "../include/index.h"

void index::build(const unordered_map<int, vector<pair<string, int>>>& docs) {
    for (const auto& [id, tokens] : docs) {
        for (const auto& [term, origPos] : tokens) {
            invertedIndex[term].insert(id);
            positionalIndex[term][id].push_back(origPos);
        }
    }
}

set<int> index::getDocs(const string& term) const {
    // if (invertedIndex.count(term)) return invertedIndex[term];
    auto it = invertedIndex.find(term);
    if (it != invertedIndex.end())
        return it->second;
    return {};
}

unordered_map<int, vector<int>> index::getPositions(const string& term) const {
    // if (positionalIndex.count(term)) return positionalIndex[term];
    auto it = positionalIndex.find(term);
    if (it != positionalIndex.end())
        return it->second;
    return {};
}

bool index::indexFilesExist(const string& iiFile, const string& piFile) const {
    ifstream inv(iiFile);
    ifstream pos(piFile);
    return inv.good() && pos.good();
}

bool index::saveInvertedIndex(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Error: Could not save inverted index to " << filename << endl;
        return false;
    }
    
    for (const auto& [term, docs] : invertedIndex) {
        out << term << ":";
        int count = 0;
        for (int id : docs) {
            if (count > 0) out << ",";
            out << id;
            count++;
        }
        out << "\n";
    }
    
    out.close();
    cout << "Saved inverted index... " << endl;
    return true;
}

bool index::loadInvertedIndex(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Warning: Could not load inverted index from " << filename << endl;
        return false;
    }
    
    invertedIndex.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        
        size_t colon = line.find(':');
        if (colon == string::npos) continue;
        
        string term = line.substr(0, colon);
        string docsStr = line.substr(colon + 1);
        
        stringstream ss(docsStr);
        string idStr;
        while (getline(ss, idStr, ',')) {
            if (!idStr.empty()) {
                int id = stoi(idStr);
                invertedIndex[term].insert(id);
            }
        }
    }
    
    in.close();
    cout << "Loaded inverted index.." << endl;
    return true;
}

bool index::savePositionalIndex(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Error: Could not save positional index to " << filename << endl;
        return false;
    }
    
    for (const auto& [term, dmap] : positionalIndex) {
        out << term << ":";
        int dcnt = 0;
        for (const auto& [id, positions] : dmap) {
            if (dcnt > 0) out << ";";
            out << id << "[";
            for (size_t i = 0; i < positions.size(); i++) {
                if (i > 0) out << ",";
                out << positions[i];
            }
            out << "]";
            dcnt++;
        }
        out << "\n";
    }
    
    out.close();
    cout << "Saved positional index.." << endl;
    return true;
}

bool index::loadPositionalIndex(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Warning: Could not load positional index from " << filename << endl;
        return false;
    }
    
    positionalIndex.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        
        size_t colon = line.find(':');
        if (colon == string::npos) continue;
        
        string term = line.substr(0, colon);
        string docsStr = line.substr(colon + 1);
        
        stringstream ss(docsStr);
        string dstart;
        while (getline(ss, dstart, ';')) {
            if (dstart.empty()) continue;
            
            size_t brac = dstart.find('[');
            if (brac == string::npos) continue;
            
            int id = stoi(dstart.substr(0, brac));
            string posStr = dstart.substr(brac + 1);
            posStr = posStr.substr(0, posStr.find(']'));
            
            stringstream posStream(posStr);
            string pos;
            while (getline(posStream, pos, ',')) {
                if (!pos.empty()) {
                    positionalIndex[term][id].push_back(stoi(pos));
                }
            }
        }
    }
    
    in.close();
    cout << "Loaded positional index.." << endl;
    return true;
}