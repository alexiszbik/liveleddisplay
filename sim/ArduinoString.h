#ifndef SIM_ARDUINO_STRING_H
#define SIM_ARDUINO_STRING_H

#include <string>

// Subset of the Arduino String API used by the scenes
class String : public std::string {
public:
    using std::string::string;

    char charAt(unsigned int index) const {
        return (*this)[index];
    }
};

#endif //SIM_ARDUINO_STRING_H
