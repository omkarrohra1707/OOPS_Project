#ifndef QUESTION_H
#define QUESTION_H

#include <string>
#include <vector>

using namespace std;

class Question {
private:
    string questionText;
    vector<string> options;
    int correctOptionIndex;

public:
    Question();
    Question(const string& text, const vector<string>& opts, int correctIndex);
    
    string getQuestionText() const;
    vector<string> getOptions() const;
    int getCorrectOptionIndex() const;
    
    void setQuestionText(const string& text);
    void setOptions(const vector<string>& opts);
    void setCorrectOptionIndex(int index);
    
    void displayQuestion() const;
    bool isCorrect(int selectedIndex) const;
};

#endif