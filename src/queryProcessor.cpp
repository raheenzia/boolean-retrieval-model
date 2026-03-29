#include "queryProcessor.h"
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iostream>

queryProcessor::queryProcessor(const index& idx, const preProcessor& pp, int totalDocs) : idx(idx), pp(pp), totalDocs(totalDocs) {}

set<int> queryProcessor::booleanAnd(const set<int>& a, const set<int>& b) {
    set<int> result;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), inserter(result, result.begin()));
    return result;
}

set<int> queryProcessor::booleanOr(const set<int>& a, const set<int>& b) {
    set<int> result;
    set_union(a.begin(), a.end(), b.begin(), b.end(), inserter(result, result.begin()));
    return result;
}

set<int> queryProcessor::booleanNot(const set<int>& a) {
    set<int> result;
    for (int i = 0; i < totalDocs; ++i) {
        if (a.find(i) == a.end()) result.insert(i);
    }
    return result;
}


//boolean query
set<int> queryProcessor::processBooleanQuery(const string& query) {
    string lower = toLower(query);

    if (lower.size() >= 2 && lower.front() == '"' && lower.back() == '"') {
        string phrase = lower.substr(1, lower.size() - 2);  // rem quotes
        return processPhraseQuery(phrase);
    }

    vector<string> tokens = splitQuery(lower); 
    // for (const auto& t : tokens) cout << "--" << t << "--";
    size_t i = 0;
    return evalTokens(tokens, i);
}

set<int> queryProcessor::evalTokens(const vector<string>& tokens, size_t& i) {
    set<int> result;
    string op = "";
    bool hasResult = false; 

    while (i < tokens.size()) {
        string token = tokens[i++];

        if (token == "(") {
            // rec calc inner parenthes
            set<int> innerResult = evalTokens(tokens, i);
            // if (result.empty() && op.empty()) result = innerResult;
            if (op == "not") {
                if (!hasResult) result = booleanNot(innerResult);                   // leading NOt
                else result = booleanAnd(result, booleanNot(innerResult)); // A AND NOT b
                hasResult = true;
            }
            else if (!hasResult) { result = innerResult; hasResult = true; }
            else applyOperator(result, innerResult, op);
            op= "";
        }
        else if (token == ")") {
            //end of current parenthes
            return result;
        }
        else if (token == "and" || token == "or" || token == "not") {
            op = token;
        }
        else {
            // term
            set<int> termDocs = idx.getDocs(pp.stem(token));
            // if (result.empty() && op.empty()) result = termDocs;
            // else{ 
            //     applyOperator(result, termDocs, op);
            //     op = "";
            // }
            if (op == "not") { 
                if (!hasResult) result = booleanNot(termDocs); 
                else result = booleanAnd(result, booleanNot(termDocs));
                hasResult = true;
            }
            else if (!hasResult) { result = termDocs; hasResult = true; }
            else applyOperator(result, termDocs, op);
            op = "";
        }
    }

    return result;
}

void queryProcessor::applyOperator(set<int>& result, const set<int>& termDocs, const string& op) {
    if (op == "and") result = booleanAnd(result, termDocs);
    else if (op == "or") result = booleanOr(result, termDocs);
    // else if (op == "not") { result = booleanNot(termDocs);
        // if (result.empty()) result = booleanNot(termDocs);  //leading NOT
        // else result = booleanAnd(result, booleanNot(termDocs));
    // }
}


// proximity query
set<int> queryProcessor::processProximityQuery(const string& query) {
    string lower = toLower(query);
    vector<string> parts = split(lower, '/');
    if (parts.size() != 2) return {}; // invalid

    vector<string> terms = splitQuery(trimQuery(parts[0]));
    if (terms.size() != 2) return {}; // only two terms allowed
    
    ///get k in int
    int k = stoi(trimQuery(parts[1]));

    //get the two terms
    string term1 = pp.stem(terms[0]);
    string term2 = pp.stem(terms[1]);

    set<int> result;
    auto pos1 = idx.getPositions(term1); 
    auto pos2 = idx.getPositions(term2);

    for (const auto& [docID, positions1] : pos1) {
        if (pos2.find(docID) == pos2.end()) continue; // term2 not in doc so skip
        const auto& positions2 = pos2[docID];
        bool dMatch = false;
        for (int p1 : positions1) {
            for (int p2 : positions2) {
                if (p2 - p1 > 0 && p2 - p1 == (k+1)) {
                    result.insert(docID);
                    dMatch = true;
                    break; //no need to check more in this doc
                }
            }
            if (dMatch) break;  //no need to check more in this doc
        }
    }

    return result;
}

//phrase queries
set<int> queryProcessor::processPhraseQuery(const string& phrase) {
    set<int> result;

    vector<string> words = splitQuery(phrase);
    vector<string> terms;
    for (const string& w : words) {
        terms.push_back(pp.stem(w));
    }

    if (terms.empty()) return {};
    if (terms.size() == 1) return idx.getDocs(terms[0]);

    auto pos1 = idx.getPositions(terms[0]);  // first ter

    for (const auto& [docID, positions1] : pos1) {
        bool dMatch = false;

        for (int p1 : positions1) {
            bool pMatch = true;

            for (int t = 1; t < (int)terms.size(); t++) {
                auto pos2 = idx.getPositions(terms[t]);

                if (pos2.find(docID) == pos2.end()) { pMatch = false; break; }

                const vector<int>& positions2 = pos2[docID];
                int expected = p1 + t;  // each term at +1 gap

                bool found = binary_search(positions2.begin(), positions2.end(), expected);
                if (!found) { pMatch = false; break; }
            }

            if (pMatch) { dMatch = true; break; }
        }

        if (dMatch) result.insert(docID);
    }

    return result;
}
