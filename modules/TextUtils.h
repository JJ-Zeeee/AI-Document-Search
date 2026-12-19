#pragma once
#include <string>
using namespace std;

// Small text helpers (the simple NLP part of the project)

string toLowerCase(const string& text);
string trim(const string& text);

// Very common words like "the" and "is" that say nothing about the topic
bool isStopWord(const string& word);

// Reads the next word as it is, only in lowercase. Returns false at the end of the text.
bool nextRawWord(const string& text, int& pos, string& word);

// "networks" -> "network"
void removePlural(string& word);

// Reads the next useful word from text, starting at position pos.
// The word is cleaned: lowercase, no punctuation, no plural "s", no stop words.
// Returns false when the text is finished.
bool nextWord(const string& text, int& pos, string& word);
