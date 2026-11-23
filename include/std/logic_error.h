#pragma once
#include <exception>
#include <xstring>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class logic_error : public exception {
public:
    explicit logic_error(const string& message) : _Str(message) {}
    virtual ~logic_error() throw();
    virtual const char* what() const throw() { return _Str.c_str(); }
private:
    string _Str;
};
}
