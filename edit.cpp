#include "editor.h"
#include <cctype>

namespace {
// Trims leading/trailing whitespace and verifies the input is a single word.
// Returns true if valid, storing the cleaned word in `out`.
bool normalizeWord(const string &input, string &out) {
    size_t left = 0;
    while (left < input.size() &&
           isspace(static_cast<unsigned char>(input[left]))) {
        left++;
    }

    size_t right = input.size();
    while (right > left &&
           isspace(static_cast<unsigned char>(input[right - 1]))) {
        right--;
    }

    if (left == right) {
        cout << "Error: Word cannot be empty.\n";
        return false;
    }

    for (size_t i = left; i < right; i++) {
        if (isspace(static_cast<unsigned char>(input[i]))) {
            cout << "Error: Please enter a single word without spaces.\n";
            return false;
        }
    }

    out = input.substr(left, right - left);
    return true;
}

// Returns the index just after the last non-whitespace character (0 if none).
size_t findTrimmedEnd(const string &text) {
    size_t end = text.size();
    while (end > 0 &&
           isspace(static_cast<unsigned char>(text[end - 1]))) {
        end--;
    }
    return end;
}
} // namespace

// Appends a single word to currentText (separated by a single space if non-empty).
void appendWord(string word) {
    string cleaned;
    if (!normalizeWord(word, cleaned)) {
        return;
    }

    size_t end = findTrimmedEnd(currentText);
    string newText;
    if (end == 0) {
        newText = cleaned;
    } else {
        newText = currentText.substr(0, end) + " " + cleaned;
    }

    if (newText.size() > static_cast<size_t>(MAX_LENGTH)) {
        cout << "Error: Text exceeds maximum length of " << MAX_LENGTH
             << " characters.\n";
        return;
    }

    saveUndoSnapshot();
    currentText = newText;
    clearStack(redoStack);

    cout << "Word appended successfully.\n";
}

// Replaces the last word in currentText with a single new word.
void replaceLastWord(string word) {
    string cleaned;
    if (!normalizeWord(word, cleaned)) {
        return;
    }

    size_t end = findTrimmedEnd(currentText);
    if (end == 0) {
        cout << "Error: No word available to replace.\n";
        return;
    }

    size_t start = end;
    while (start > 0 &&
           !isspace(static_cast<unsigned char>(currentText[start - 1]))) {
        start--;
    }

    string newText = currentText.substr(0, start) + cleaned;

    if (newText.size() > static_cast<size_t>(MAX_LENGTH)) {
        cout << "Error: Text exceeds maximum length of " << MAX_LENGTH
             << " characters.\n";
        return;
    }

    if (newText == currentText) {
        cout << "Last word is already \"" << cleaned << "\".\n";
        return;
    }

    saveUndoSnapshot();
    currentText = newText;
    clearStack(redoStack);

    cout << "Last word replaced successfully.\n";
}