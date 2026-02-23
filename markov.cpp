#include "markov.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <vector>

using namespace std;

string joinWords(const string words[], int startIndex, int count) {
    string result;
    for (int i = 0; i < count; ++i) {
        if (i > 0) result += " ";
        result += words[startIndex + i];
    }
    return result;
}

int readWordsFromFile(string filename, string words[], int maxWords) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return -1;
    int count = 0;
    while (count < maxWords && inFile >> words[count]) {
        ++count;
    }
    inFile.close();
    return count;
}

int buildMarkovChain(const string words[], int numWords, int order, string prefixes[], string suffixes[], int maxChainSize) {
    int count = 0;
    if (order < 1) return 0;
    for (int i = 0; i <= numWords - order - 1; ++i) {
        if (count >= maxChainSize) break;
        string prefix = joinWords(words, i, order);
        string suffix = words[i + order];
        prefixes[count] = prefix;
        suffixes[count] = suffix;
        ++count;
    }
    return count;
}

string getRandomSuffix(const string prefixes[], const string suffixes[], int chainSize, string currentPrefix) {
    int matchCount = 0;
    for (int i = 0; i < chainSize; ++i) {
        if (prefixes[i] == currentPrefix) ++matchCount;
    }
    if (matchCount == 0) return "";
    int pick = rand() % matchCount;
    int found = 0;
    for (int i = 0; i < chainSize; ++i) {
        if (prefixes[i] == currentPrefix) {
            if (found == pick) return suffixes[i];
            ++found;
        }
    }
    return "";
}

string getRandomPrefix(const string prefixes[], int chainSize) {
    if (chainSize <= 0) return "";
    int idx = rand() % chainSize;
    return prefixes[idx];
}

string generateText(const string prefixes[], const string suffixes[], int chainSize, int order, int numWords) {
    if (chainSize <= 0 || numWords <= 0) return "";
    string currentPrefix = getRandomPrefix(prefixes, chainSize);
    if (currentPrefix.empty()) return "";
    string result = currentPrefix;


    // tokenize currentPrefix into lastWords and ensure it contains at most 'order' words
    std::vector<std::string> lastWords;
    {
        istringstream iss(currentPrefix);
        string w;
        while (iss >> w) lastWords.push_back(w);
        // keep only the last 'order' words if prefix somehow larger
        while ((int)lastWords.size() > order) lastWords.erase(lastWords.begin());
    }
    // If the randomly chosen prefix already contains >= numWords words,
    // return the first numWords words of that prefix.
    if ((int)lastWords.size() >= numWords) {
        string temp[3];
        for (int j = 0; j < numWords; ++j) temp[j] = lastWords[j];
        return joinWords(temp, 0, numWords);
    }

    int wordsToGenerate = numWords - (int)lastWords.size();
    for (int i = 0; i < wordsToGenerate; ++i) {
        string newWord = getRandomSuffix(prefixes, suffixes, chainSize, currentPrefix);
        if (newWord.empty()) break;
        result += " ";
        result += newWord;

        // update sliding window
        lastWords.push_back(newWord);
        if ((int)lastWords.size() > order) lastWords.erase(lastWords.begin());

        // rebuild currentPrefix from lastWords
        string temp[3];
        int useCount = (int)lastWords.size();
        for (int j = 0; j < useCount; ++j) temp[j] = lastWords[j];
        currentPrefix = joinWords(temp, 0, useCount);
    }

    return result;
}