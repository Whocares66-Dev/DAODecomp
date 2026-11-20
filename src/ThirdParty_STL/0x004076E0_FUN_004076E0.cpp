// Candidate for 0x004076E0 FUN_004076E0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct _Ctypevec {};
namespace std {
template<class T> class ctype;
template<> class ctype<wchar_t> {
public:
    virtual ~ctype();
    virtual bool vf1();
    virtual bool vf2();
    virtual bool vf3();
    virtual bool vf4();
    virtual bool vf5();
    virtual bool vf6();
    virtual wchar_t do_tolower(wchar_t) const;
    virtual wchar_t* do_is(const wchar_t*, const wchar_t*, short*) const;
    int unk4;
    _Ctypevec data;
};
}
extern wchar_t* __cdecl _Getwctypes(const wchar_t*, const wchar_t*, short*, _Ctypevec*);

// FUNCTION: 0x004076E0
wchar_t* std::ctype<wchar_t>::do_is(const wchar_t* first, const wchar_t* last, short* table) const {
    return _Getwctypes(first, last, table, (_Ctypevec*)((const char*)this + 8));
}
