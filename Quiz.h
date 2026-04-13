#ifndef QUIZ_H
#define QUIZ_H

#include "Question.h"
#include <string>
#include <vector>

using namespace std;

class Quiz {
private:
    string quizName;
    vector<Question> questions;

public:
    Quiz();
    Quiz(const string& name);
    
    string getQuizName() const;
    vector<Question>& getQuestions();
    int getTotalQuestions() const;
    
    void setQuizName(const string& name);
    void addQuestion(const Question& question);
    
    int takeQuiz() const;
};

#endif