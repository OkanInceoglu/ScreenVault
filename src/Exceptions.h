#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class InvalidDimensionException : public std::exception {
private:
    std::string message;

public:
    explicit InvalidDimensionException(const std::string& msg)
        : message("Invalid Dimension Error: " + msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidModelNameException : public std::exception {
private:
    std::string message;

public:
    explicit InvalidModelNameException(const std::string& msg)
        : message("Invalid Model Name Error: " + msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidPriceException : public std::exception {
private:
    std::string message;

public:
    explicit InvalidPriceException(const std::string& msg)
        : message("Invalid Price Error: " + msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif
