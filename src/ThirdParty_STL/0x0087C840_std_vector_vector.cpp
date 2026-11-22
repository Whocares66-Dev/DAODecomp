// Declare the overloads used below alongside the shared declarations.
#define source source); wstring(const wchar_t* text
#define Entry(...) Entry(__VA_ARGS__); Entry()
#include "InputMapper/Entry.h"
#undef Entry
#undef source

#include <stddef.h>
#include <string.h>

inline InputMapper::Entry::Entry()
    : text((memset(this, 0, offsetof(InputMapper::Entry, text)), L"")) {}

namespace std {
struct _Vector_base {
    int unk0;
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    _Vector_base() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~_Vector_base();
};
template<class T> struct vector : _Vector_base {
    void _Construct_n(unsigned int n, T value);
    vector(unsigned int n);
    ~vector();
};
}

// FUNCTION: 0x0087C840 std::vector<InputMapper::Entry>::vector
template<class T> std::vector<T>::vector(unsigned int n) {
    if (n > 0) _Construct_n(n, T());
}
void FUN_0087C840(unsigned int n) { std::vector<InputMapper::Entry> v(n); }

