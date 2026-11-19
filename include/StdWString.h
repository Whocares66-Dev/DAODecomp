// Shared stand-in for std::wstring (VC2005 basic_string<wchar_t>, 0x1c bytes). Only the layout and the
// out-of-line members that matched files call; none are defined. Consolidated from the per-file copies
// in the LocString prototype.
#ifndef STDWSTRING_H
#define STDWSTRING_H

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const char* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring& operator=(const wchar_t* s);
    void append(const wstring& s);
    wstring operator+(const wstring& right) const;
    wchar_t* c_str() { wchar_t* p = *(wchar_t**)buf; if (cap < 8) p = buf; return p; }
    int compare(unsigned pos, unsigned len, const wchar_t* s, unsigned n);

    int pad0;                       // allocator
#ifdef STDWSTRING_GS_BUFFER
    // The real _Bx is a union of buf[8] and ptr, but VC2005 /GS ignores arrays inside unions. Functions whose
    // original has a security cookie only because of a visible character array in a std::wstring local
    // define STDWSTRING_GS_BUFFER to get that array (ptr is then unavailable; use *(wchar_t**)buf).
    wchar_t buf[8];
#else
    union {                         // _Bx: SSO buffer or heap pointer
        wchar_t buf[8];
        wchar_t* ptr;
    };
#endif
    unsigned size;                  // 0x14 _Mysize
    unsigned cap;                   // 0x18 _Myres
};
}

#endif
