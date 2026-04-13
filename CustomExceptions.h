#ifndef CUSTOM_EXCEPTIONS_H
#define CUSTOM_EXCEPTIONS_H

#include <exception>
#include <string>

using namespace std;

class InvalidOptionException : public exception {
private:
    string message;
public:
    InvalidOptionException() : message("Error: Invalid option selected!") {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif