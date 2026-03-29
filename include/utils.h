#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

string toLower(const string& str);
vector<string> split(const string& str, char delimiter=' ');
string trim(const string& str);
vector<string> splitQuery(const string& str);
string trimQuery(const string& str);   

#endif