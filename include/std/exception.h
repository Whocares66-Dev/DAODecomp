#pragma once

namespace std {
class exception {
public:
    exception();
    virtual ~exception();
    virtual const char* what() const;
    char* message;
    int _m_doFree;
};
}


