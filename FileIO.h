#pragma once

#include <iostream>
#include <string>

using namespace std;

inline void writeField(ostream& os, string value)
{
    os << value << '|';
}

inline void writeField(ostream& os, int value)
{
    os << value << '|';
}

inline void writeField(ostream& os, double value)
{
    os << value << '|';
}

inline void writeField(ostream& os, bool value)
{
    os << (value ? "1" : "0") << '|';
}

inline string readStrField(istream& is)
{
    string value;
    getline(is, value, '|');
    return value;
}

inline int readIntField(istream& is, int fallback = 0)
{
    string value = readStrField(is);
    try {
        return stoi(value);
    }
    catch (...) {
        return fallback;
    }
}

inline double readDoubleField(istream& is, double fallback = 0.0)
{
    string value = readStrField(is);
    try {
        return stod(value);
    }
    catch (...) {
        return fallback;
    }
}

inline bool readBoolField(istream& is)
{
    return readStrField(is) == "1";
}
