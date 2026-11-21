#pragma once
#include <exception>
#include <xstring>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class runtime_error : public exception {
public:
    explicit runtime_error(const string& s) : _Str(s) {}
    virtual ~runtime_error() throw();
    virtual const char* what() const throw() { return _Str.c_str(); }
private:
    string _Str;
};
}
