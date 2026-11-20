#include <string.h>
namespace OC3Ent {
namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
template<class T> __forceinline void FxSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}
template<class T> struct FxArrayBase {
    T* data;
    unsigned int size;
    unsigned int length;
    FxArrayBase() : data(0), size(0), length(0) {}
    __forceinline FxArrayBase(unsigned int n)
        : data(n ? static_cast<T*>(FxAlloc(n)) : 0), size(n), length(0) {}
    __forceinline ~FxArrayBase() { FxFree(data, size); }
    __forceinline void Swap(FxArrayBase& other) {
        FxSwap(data, other.data);
        FxSwap(size, other.size);
        FxSwap(length, other.length);
    }
};
class FxString {
public:
    FxArrayBase<char> buf;
    FxString(const char* __restrict str, unsigned int len);
};
}
}

// FUNCTION: 0x0084C930
OC3Ent::Face::FxString::FxString(const char* __restrict str, unsigned int len) {
    if (str) {
        if (len == 0xFFFFFFFF)
        {
            len = strlen(str);
        }
        if (len) {
            FxArrayBase<char> temp(len + 1);
            memcpy(temp.data, str, len);
            temp.length = len;
            buf.Swap(temp);
            buf.data[buf.length] = 0;
        }
    }
}
