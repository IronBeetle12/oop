#ifndef ERRORS_H
#define ERRORS_H

#include <stdexcept>

class exit_request : public std::exception {
    public:
        const char* what() const noexcept override { 
            return "goodbye"; 
        }
};

class stream_error : public std::runtime_error {
    public:
        stream_error(const std::string& s) : std::runtime_error(s) {}
};


#endif
