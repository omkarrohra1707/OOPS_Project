#ifndef QUIZ_MANAGER_H
#define QUIZ_MANAGER_H

#include "Quiz.h"
#include <vector>
#include <string>

using namespace std;

class QuizManager {
private:
    vector<Quiz> quizzes;
    
    void displayAvailableQuizzes() const;
    Quiz* selectQuiz();
    void displayResult(int score, int totalQuestions) const;
    
public:
    QuizManager();
    
    void createQuiz();
    void takeQuiz();
};

#endif