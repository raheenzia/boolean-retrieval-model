#ifndef QUERYPROCESSOR_H
#define QUERYPROCESSOR_H
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include "index.h"
#include "preProcessor.h"

using namespace std;

class queryProcessor {
private:
    const index& idx;                 //indexes
    const preProcessor& pp;            //for preprocess query
    int totalDocs;                    //for NOT

    set<int> booleanAnd(const set<int>& a, const set<int>& b);
    set<int> booleanOr(const set<int>& a, const set<int>& b);
    set<int> booleanNot(const set<int>& a);

    set<int> evalTokens(const vector<string>& tokens, size_t& i);
    void applyOperator(set<int>& result, const set<int>& termDocs, const string& op);


public:
    queryProcessor(const index& idx, const preProcessor& pp, int totalDocs);

    //for al typw of queries
    set<int> processBooleanQuery(const string& query);
    set<int> processProximityQuery(const string& query);
    set<int> processPhraseQuery(const string& phrase);

};

#endif