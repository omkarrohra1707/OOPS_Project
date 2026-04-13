#include "Question.h"
#include <iostream>

using namespace std;

Question::Question() : correctOptionIndex(-1) {}

Question::Question(const string& text, const vector<string>& opts, int correctIndex)
    : questionText(text), options(opts), correctOptionIndex(correctIndex) {}

string Question::getQuestionText() const {
    return questionText;
}

vector<string> Question::getOptions() const {
    return options;
}

int Question::getCorrectOptionIndex() const {
    return correctOptionIndex;
}

void Question::setQuestionText(const string& text) {
    questionText = text;
}

void Question::setOptions(const vector<string>& opts) {
    options = opts;
}

void Question::setCorrectOptionIndex(int index) {
    correctOptionIndex = index;
}

void Question::displayQuestion() const {
    cout << "\n" << questionText << endl;
    cout << "----------------------------------------" << endl;
    char optionLetter = 'A';
    for (const auto& option : options) {
        cout << optionLetter << ". " << option << endl;
        optionLetter++;
    }
    cout << "----------------------------------------" << endl;
}

bool Question::isCorrect(int selectedIndex) const {
    return selectedIndex == correctOptionIndex;
}