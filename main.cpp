#include <iostream>
#include <cstdlib>
#include <ctime>
#include "markov.h"

using namespace std;

int main() {
    srand((unsigned)time(0));

    string filename;
    cout << "Enter input filename: ";
    getline(cin, filename);

    int order;
    cout << "Enter order (1, 2, or 3): ";
    cin >> order;

    int numWords;
    cout << "Enter number of words to generate: ";
    cin >> numWords;

    const int MAX_WORDS = 100000;
    const int MAX_CHAIN = 100000;
    static string words[MAX_WORDS];
    static string prefixes[MAX_CHAIN];
    static string suffixes[MAX_CHAIN];

    int wordCount = readWordsFromFile(filename, words, MAX_WORDS);
    if (wordCount < 0) {
        cerr << "Failed to open file: " << filename << endl;
        return 1;
    }

    int chainSize = buildMarkovChain(words, wordCount, order, prefixes, suffixes, MAX_CHAIN);
    if (chainSize <= 0) {
        cerr << "Markov chain is empty (not enough words)." << endl;
        return 1;
    }

    string output = generateText(prefixes, suffixes, chainSize, order, numWords);
    cout << "\nGenerated text:\n" << output << endl;

    return 0;
}