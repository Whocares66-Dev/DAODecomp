#include <stddef.h>
void __cdecl operator delete(void*) throw();
namespace ECBase { struct ECString { static wchar_t s_emptyChars[]; }; }
namespace std {
struct wstring {
    int allocator;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned size, capacity;
    wstring();
    ~wstring() throw() { if (capacity >= 8) operator delete(storage.ptr); }
    wstring& assign(const wstring&, unsigned, unsigned);
    wstring& operator=(const wstring& rhs) { return assign(rhs, 0, -1); }
};
__declspec(noinline) wstring::wstring() { size = 0; }
wstring operator+(const wchar_t*, const wstring&);
}
// Constructs the concatenation of a nullable wide string and a wide string.
// FUNCTION: 0x004C35F0
std::wstring ConcatWString(const wchar_t* lhs, const std::wstring& rhs) {
    if (!lhs) lhs = ECBase::ECString::s_emptyChars;
    std::wstring result;
    result = lhs + rhs;
    return result;
}



