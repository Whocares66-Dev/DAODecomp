#include <stddef.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" int __cdecl memcpy_s(void*, size_t, const void*, size_t);

namespace std {
template<class T> class ctype;
template<> class ctype<char> {
public:
    int vfunction8(void* first, int last, void* destination, unsigned capacity);
};
}

// FUNCTION: 0x004E20A0
int std::ctype<char>::vfunction8(void* first, int last, void* destination, unsigned capacity) {
    if (capacity < (unsigned)((char*)last - (char*)first))
        _invalid_parameter_noinfo();
    memcpy_s(destination, capacity, first, (char*)last - (char*)first);
    return last;
}
