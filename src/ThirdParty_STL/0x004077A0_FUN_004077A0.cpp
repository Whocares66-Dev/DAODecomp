struct _Ctypevec { int a, b; };
namespace std {
template<class T> class ctype;
template<> class ctype<wchar_t> { public: int pad[2]; _Ctypevec data; wchar_t* vfunction6(wchar_t*, wchar_t*); };
}
extern unsigned short _Towlower(unsigned short, _Ctypevec*);

// FUNCTION: 0x004077A0
wchar_t* std::ctype<wchar_t>::vfunction6(wchar_t* first, wchar_t* last) {
    while (first != last) {
        *first = (wchar_t)_Towlower(*first, &data);
        ++first;
    }
    return first;
}
