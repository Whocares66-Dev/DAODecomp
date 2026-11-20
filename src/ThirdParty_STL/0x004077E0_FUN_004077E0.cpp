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
    virtual wchar_t do_toupper(wchar_t) const;
    int unk4;
    _Ctypevec data;
};
}
extern wchar_t __cdecl _Towupper(wchar_t, _Ctypevec*);

// FUNCTION: 0x004077E0
wchar_t std::ctype<wchar_t>::do_toupper(wchar_t c) const {
    return _Towupper(c, (_Ctypevec*)((const char*)this + 8));
}
