#pragma once
#include <string>
using namespace std;

string toLowerCase(const string& text);
string trim(const string& text);

bool isStopWord(const string& word);

bool nextRawWord(const string& text, int& pos, string& word);

void removePlural(string& word);

// Reads the next useful word from text, starting at position pos.
// The word is cleaned: lowercase, no punctuation, no plural "s", no stop words.
// Returns false when the text is finished.
bool nextWord(const string& text, int& pos, string& word);
