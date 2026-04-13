#include "QuizManager.h"
#include <iostream>
#include <limits>

using namespace std;

QuizManager::QuizManager() {
    // No sample quizzes - starts empty
    cout << "Welcome to Online Quiz Engine!" << endl;
    cout << "No quizzes available. Please create a quiz first." << endl;
}

void QuizManager::displayAvailableQuizzes() const {
    if (quizzes.empty()) {
        cout << "\nNo quizzes available. Please create a quiz first!" << endl;
        return;
    }
    
    cout << "\n========== Available Quizzes ==========" << endl;
    for (size_t i = 0; i < quizzes.size(); i++) {
        cout << (i + 1) << ". " << quizzes[i].getQuizName() 
             << " (" << quizzes[i].getTotalQuestions() << " questions)" << endl;
    }
    cout << "========================================" << endl;
}

Quiz* QuizManager::selectQuiz() {
    if (quizzes.empty()) {
        return nullptr;
    }
    
    displayAvailableQuizzes();
    
    int choice;
    cout << "Select quiz (1-" << quizzes.size() << "): ";
    cin >> choice;
    
    if (cin.fail() || choice < 1 || choice > static_cast<int>(quizzes.size())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid selection!" << endl;
        return nullptr;
    }
    
    return &quizzes[choice - 1];
}

void QuizManager::displayResult(int score, int totalQuestions) const {
    double percentage = (static_cast<double>(score) / totalQuestions) * 100;
    
    cout << "\n========================================" << endl;
    cout << "           QUIZ COMPLETED!" << endl;
    cout << "========================================" << endl;
    cout << "Final Score: " << score << " / " << totalQuestions << endl;
    cout << "Percentage: " << percentage << "%" << endl;
    
    // Display grade based on percentage
    cout << "Grade: ";
    if (percentage >= 90) {
        cout << "A+ (Excellent!)" << endl;
    } else if (percentage >= 80) {
        cout << "A (Very Good!)" << endl;
    } else if (percentage >= 70) {
        cout << "B (Good!)" << endl;
    } else if (percentage >= 60) {
        cout << "C (Satisfactory)" << endl;
    } else if (percentage >= 50) {
        cout << "D (Need Improvement)" << endl;
    } else {
        cout << "F (Better luck next time!)" << endl;
    }
    cout << "========================================" << endl;
}

void QuizManager::createQuiz() {
    string quizName;
    int numQuestions;
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    cout << "\n========== Create New Quiz ==========" << endl;
    cout << "Enter quiz name: ";
    getline(cin, quizName);
    
    cout << "Enter number of questions: ";
    cin >> numQuestions;
    
    if (cin.fail() || numQuestions <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid number of questions!" << endl;
        return;
    }
    
    Quiz newQuiz(quizName);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    for (int i = 0; i < numQuestions; i++) {
        cout << "\n--- Question " << (i + 1) << " ---" << endl;
        
        string questionText;
        cout << "Enter question: ";
        getline(cin, questionText);
        
        vector<string> options(4);
        cout << "Enter option A: ";
        getline(cin, options[0]);
        cout << "Enter option B: ";
        getline(cin, options[1]);
        cout << "Enter option C: ";
        getline(cin, options[2]);
        cout << "Enter option D: ";
        getline(cin, options[3]);
        
        char correctOption;
        cout << "Enter correct option (A/B/C/D): ";
        cin >> correctOption;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        correctOption = toupper(correctOption);
        int correctIndex = correctOption - 'A';
        
        Question q(questionText, options, correctIndex);
        newQuiz.addQuestion(q);
    }
    
    quizzes.push_back(newQuiz);
    cout << "\n✓ Quiz '" << quizName << "' created successfully!" << endl;
}

void QuizManager::takeQuiz() {
    if (quizzes.empty()) {
        cout << "\nNo quizzes available! Please create a quiz first." << endl;
        return;
    }
    
    Quiz* selectedQuiz = selectQuiz();
    if (selectedQuiz == nullptr) {
        return;
    }
    
    cout << "\nStarting quiz: " << selectedQuiz->getQuizName() << endl;
    cout << "Total questions: " << selectedQuiz->getTotalQuestions() << endl;
    cout << "\nInstructions:" << endl;
    cout << "- Enter A, B, C, or D to answer" << endl;
    cout << "- You must select an option to proceed" << endl;
    cout << "\nPress Enter to begin...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    
    int score = selectedQuiz->takeQuiz();
    displayResult(score, selectedQuiz->getTotalQuestions());
}