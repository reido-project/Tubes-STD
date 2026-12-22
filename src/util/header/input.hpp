#ifndef STRUKDAT_INPUT_HPP
#define STRUKDAT_INPUT_HPP

#include <string>

using std::string;

typedef unsigned int uint;

int parsePositiveInt(const string &text);
uint readUint(const string &prompt);
string readNonEmptyString(const string &prompt);

#endif //STRUKDAT_INPUT_HPP
