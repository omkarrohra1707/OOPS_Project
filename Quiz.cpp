#include "Quiz.h"
#include "CustomExceptions.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

Quiz::Quiz() {}

Quiz::Quiz(const string& name) : quizName(name) {}

string Quiz::getQuizName() const {
    return quizName;
}

vector<Question>& Quiz::getQuestions() {
    return questions;
}

int Quiz::getTotalQuestions() const {
    return questions.size();
}

void Quiz::setQuizName(const string& name) {
    quizName = name;
}

void Quiz::addQuestion(const Question& question) {
    questions.push_back(question);
}

int Quiz::takeQuiz() const {
    int score = 0;
    
    for (size_t i = 0; i < questions.size(); i++) {
        const Question& currentQuestion = questions[i];
        
        cout << "\n========== Question " << (i + 1) << " of " << questions.size() << " ==========" << endl;
        currentQuestion.displayQuestion();
        
        bool answered = false;
        string userInput;
        
        while (!answered) {
            cout << "Your answer (A/B/C/D): ";
            cin >> userInput;
            
            try {
                // Convert input to uppercase
                transform(userInput.begin(), userInput.end(), userInput.begin(), ::toupper);
                
                // Validate input (A-D)
                if (userInput.length() != 1 || userInput[0] < 'A' || userInput[0] > 'D') {
                    throw InvalidOptionException();
                }
                
                // Convert to index (A=0, B=1, C=2, D=3)
                int selectedIndex = userInput[0] - 'A';
                
                if (currentQuestion.isCorrect(selectedIndex)) {
                    score++;
                    cout << "\n Correct!" << endl;
                } else {
                    char correctLetter = 'A' + currentQuestion.getCorrectOptionIndex();
                    cout << "\n Incorrect! The correct answer was " << correctLetter << "." << endl;
                }
                
                answered = true;
            } 
            catch (const InvalidOptionException& e) {
                cout << e.what() << endl;
                cout << "Please enter A, B, C, or D." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
        }
    }
    
    return score;
}