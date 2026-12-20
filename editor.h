#ifndef EDITOR_H
#define EDITOR_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_LENGTH = 80;
const int STACK_CAPACITY = 10;

struct Stack {
    string snapshots[STACK_CAPACITY];
    int top = -1;
};

extern string currentText;
extern Stack undoStack;
extern Stack redoStack;

// Member 1
bool isEmpty(Stack &s);
bool isFull(Stack &s);
void push(Stack &s, string text);
string pop(Stack &s);
void clearStack(Stack &s);
int stackSize(Stack &s);

// Member 2
void appendWord(string word);
void replaceLastWord(string word);

// Member 3
void deleteLastWord();
void displayText();
void clearLine();

// Member 4
void saveUndoSnapshot();
void undo();

// Member 5
void redo();
void showHistorySizes();

// Member 6
void displayMenu();

#endif