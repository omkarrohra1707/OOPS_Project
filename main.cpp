#include "QuizManager.h"
#include <iostream>
#include <limits>

using namespace std;

int main() {
    QuizManager quizManager;
    int choice;
    
    while (true) {
        cout << "\n========================================" << endl;
        cout << "      ONLINE QUIZ ENGINE" << endl;
        cout << "========================================" << endl;
        cout << "1. Take a Quiz" << endl;
        cout << "2. Make a Quiz" << endl;
        cout << "3. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }
        
        switch (choice) {
            case 1:
                quizManager.takeQuiz();
                break;
            case 2:
                quizManager.createQuiz();
                break;
            case 3:
                cout << "Thank you for using the Online Quiz Engine!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please select 1, 2, or 3." << endl;
        }
    }
    
    return 0;
}