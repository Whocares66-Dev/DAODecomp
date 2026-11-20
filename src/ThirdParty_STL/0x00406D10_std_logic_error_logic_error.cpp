#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class exception { public: virtual ~exception() throw(); virtual void vf04(); };
class logic_error : public exception {
public:
    logic_error(const char* message);
    virtual ~logic_error() throw();
    virtual void vf04();
private:
    int pad04[3];
    union { char inlineData[16]; void* ptr; } storage;
    int length;
    unsigned int capacity;
};
}
void __cdecl operator_delete(void* p);
// FUNCTION: 0x00406D10 std::logic_error::~logic_error
std::logic_error::~logic_error() throw() {
    _ReadWriteBarrier();
    if (capacity >= 16) operator_delete(storage.ptr);
    capacity = 15;
    length = 0;
    storage.inlineData[0] = 0;
}


