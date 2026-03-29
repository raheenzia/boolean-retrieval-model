#include "../include/porterStemmer.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace std;

static bool isVowel(char c) {
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

//for word
static bool hasVowel(const string& word) {
    for (char c : word) {
        if (isVowel(c)) return true;
    }
    return false;
}

//for suffixes: 
static bool endsWith(const string& word, const string& suffix) {
    if (word.length() < suffix.length()) return false;
    return word.compare(word.length() - suffix.length(), suffix.length(), suffix) == 0;
}

static string replaceSuffix(const string& word, const string& suffix, const string& replacement) {
    if (endsWith(word, suffix)) {
        return word.substr(0, word.length() - suffix.length()) + replacement;
    }
    return word;
}

static string removeSuffix(const string& word, const string& suffix) {
    if (endsWith(word, suffix)) {
        return word.substr(0, word.length() - suffix.length());
    }
    return word;
}

string PorterStemmer::stem(const string& word) {
    if (word.length() <= 2) return word;
    
    string w = word;
    
    // rem prefix
    vector<string> prefixes = {"kilo", "micro", "milli", "intra", "ultra","mega", "nano", "pico", "pseudo"};
    for (const string& prefix : prefixes) {
        if (w.length() > prefix.length() && w.substr(0, prefix.length()) == prefix) {
            w = w.substr(prefix.length());
            break;
        }
    }
    
    // 1
    if (endsWith(w, "sses")) {
        w = w.substr(0, w.length() - 2);
    }
    else if (endsWith(w, "ies")) {
        w = w.substr(0, w.length() - 2);
    }
    // else if (endsWith(w, "es")) {
    //     w = w.substr(0, w.length() - 2);
    // } //no need for es
    else if (endsWith(w, "s")) {
        if (w.length() >= 2 && w[w.length() - 2] != 's') {
            w = w.substr(0, w.length() - 1); 
        }
    }
    

    if (endsWith(w, "eed")) {
        string stem = w.substr(0, w.length() - 3);
        if (hasVowel(stem)) {
            w = stem + "ee"; 
        }
    }
    else if (endsWith(w, "ed") || endsWith(w, "ing")) {
        string stem;
        if (endsWith(w, "ed")) {
            stem = w.substr(0, w.length() - 2);
        } else {
            stem = w.substr(0, w.length() - 3);
        }
        
        if (hasVowel(stem)) {
            w = stem;
            
            // special 
            if (endsWith(w, "at") || endsWith(w, "bl") || endsWith(w, "iz")) {
                w += "e";
            }
            //remove double letter fromend except l, s, z for runn
            else if (w.length() >= 2 && w[w.length() - 1] == w[w.length() - 2] && w[w.length() - 1] != 'l' && w[w.length() - 1] != 's' && w[w.length() - 1] != 'z') {
                w = w.substr(0, w.length() - 1);
            }
        }
    }
    
    //special y-->i
    if (endsWith(w, "y")) {
        string stem = w.substr(0, w.length() - 1);
        if (hasVowel(stem)) {
            w = stem + "i"; 
        }
    }
    
    //2 
    w = replaceSuffix(w, "ational", "ate");
    w = replaceSuffix(w, "tional", "tion");
    w = replaceSuffix(w, "enci", "ence");
    w = replaceSuffix(w, "anci", "ance");
    w = replaceSuffix(w, "izer", "ize");
    w = replaceSuffix(w, "abli", "able");
    w = replaceSuffix(w, "alli", "al");
    w = replaceSuffix(w, "entli", "ent");
    w = replaceSuffix(w, "eli", "e");
    w = replaceSuffix(w, "ousli", "ous");
    w = replaceSuffix(w, "ization", "ize");
    w = replaceSuffix(w, "ation", "ate");
    w = replaceSuffix(w, "ator", "ate");
    w = replaceSuffix(w, "alism", "al");
    w = replaceSuffix(w, "iveness", "ive");
    w = replaceSuffix(w, "fulness", "ful");
    w = replaceSuffix(w, "ousness", "ous");
    w = replaceSuffix(w, "aliti", "al");
    w = replaceSuffix(w, "iviti", "ive");
    w = replaceSuffix(w, "biliti", "ble");
    
    //3 
    w = replaceSuffix(w, "icate", "ic");
    w = replaceSuffix(w, "ative", "");
    w = replaceSuffix(w, "alize", "al");
    w = replaceSuffix(w, "iciti", "ic");
    w = replaceSuffix(w, "ical", "ic");
    w = replaceSuffix(w, "ful", "");
    w = replaceSuffix(w, "ness", "");
    
    //4 
    vector<string> suffixes = {"al", "ance", "ence", "er", "ic", "able", "ible","ant", "ement", "ment", "ent", "ion", "ou", "ism","ate", "iti", "ous", "ive", "ize"};
    
    for (const string& suffix : suffixes) {
        if (endsWith(w, suffix)) {
            string stem = w.substr(0, w.length() - suffix.length());
            // ONLY remove if >5  ie not in action for sampe query uses action 
            if (stem.length() >=5) {
                if (suffix == "ion") {
                    if (stem.length() > 0 && (stem[stem.length() - 1] == 's' || stem[stem.length() - 1] == 't')) {
                        w = stem;
                        break;
                    }
                } else {
                    w = stem;
                    break;
                }
            }
        }
    }
    //5
    if (endsWith(w, "e") && w.length() >= 2) {
        // string stem = w.substr(0, w.length() - 1);
        char seclast = w[w.length() - 2];
        if (!isVowel(seclast)) {
            w = w.substr(0, w.length() - 1);
        }
    }

    
    return w;
}