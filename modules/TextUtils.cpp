#include "TextUtils.h"

string toLowerCase(const string& text) {
    string result = text;
    for (int i = 0; i < (int)result.length(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = result[i] + 32;
    }
    return result;
}

static bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

string trim(const string& text) {
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && isSpace(text[start]))
        start++;
    while (end >= start && isSpace(text[end]))
        end--;
    return text.substr(start, end - start + 1);
}

bool isStopWord(const string& word) {
    static const string stopWords[] = {
        "a", "about", "after", "all", "also", "an", "and", "any", "are", "as", "at",
        "be", "because", "been", "before", "between", "both", "but", "by", "can",
        "do", "does", "each", "even", "every", "for", "from", "had", "has", "have",
        "he", "her", "his", "how", "if", "in", "into", "is", "it", "its", "just",
        "like", "made", "make", "many", "may", "more", "most", "much", "no", "not",
        "of", "often", "on", "one", "only", "or", "other", "our", "out", "over",
        "she", "so", "some", "such", "than", "that", "the", "their", "them", "then",
        "there", "these", "they", "this", "those", "through", "to", "too", "two",
        "up", "use", "used", "using", "very", "was", "we", "were", "what", "when",
        "where", "which", "while", "who", "why", "will", "with", "without", "would",
        "you", "your"
    };
    int total = sizeof(stopWords) / sizeof(stopWords[0]);
    for (int i = 0; i < total; i++) {
        if (stopWords[i] == word)
            return true;
    }
    return false;
}

static bool isLetterOrDigit(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

bool nextRawWord(const string& text, int& pos, string& word) {
    int length = (int)text.length();
    while (pos < length && !isLetterOrDigit(text[pos]))         // skip spaces and punctuation
        pos++;
    if (pos == length)
        return false;

    int start = pos;
    while (pos < length && isLetterOrDigit(text[pos]))
        pos++;
    word = toLowerCase(text.substr(start, pos - start));
    return true;
}

// "networks" and "network" should match, so a plural "s" is removed
void removePlural(string& word) {
    int last = (int)word.length() - 1;
    if (last >= 3 && word[last] == 's' && word[last - 1] != 's')
        word = word.substr(0, last);
}

bool nextWord(const string& text, int& pos, string& word) {
    while (nextRawWord(text, pos, word)) {
        if (word.length() < 2 || isStopWord(word))
            continue;
        removePlural(word);
        return true;
    }
    return false;
}
