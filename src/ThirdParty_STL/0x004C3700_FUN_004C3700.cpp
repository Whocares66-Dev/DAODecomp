#include <xstring>
// Additional string overloads used here are absent from the shared header.
#define replace(a,b,c) replace(a,b,c); basic_string& append(const basic_string&); basic_string& operator+=(long)
#define AssignInt(a,b) AssignInt(a,b); void FromLong(long, const wchar_t*)
#pragma push_macro("throw")
// Preserve the original out-of-line wide-string destructor call.
#define throw(...) throw() ; void unusedDestructorBody() __pragma(pop_macro("throw"))
#pragma auto_inline(off)
#include "ECBase/ECString.h"
#pragma auto_inline(on)
#undef AssignInt
#undef replace

// Own the string initialized by FromLong without default-constructing it first.
struct IntegerString {
    char storage[sizeof(std::wstring)];
    __forceinline IntegerString(long value) {
        ((ECBase::ECString*)this)->FromLong(value, 0);
    }
    __forceinline ~IntegerString() throw() { ((std::wstring*)this)->~basic_string(); }
};
// Converts a long to text and appends it to this string.
// FUNCTION: 0x004C3700
std::wstring& std::wstring::operator+=(long value) {
    IntegerString text(value);
    return append(*(std::wstring*)&text);
}


