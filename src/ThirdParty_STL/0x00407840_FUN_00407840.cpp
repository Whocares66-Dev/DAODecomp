namespace std { template<class T> class ctype; template<> class ctype<wchar_t> { public: int pad[6]; wchar_t do_widen(char c) const; }; }
extern int _Mbrtowc(wchar_t*, const char*, unsigned int, unsigned int*, const void*);
// FUNCTION: 0x00407840
wchar_t std::ctype<wchar_t>::do_widen(char c) const {
    wchar_t result;
    char input = c;
    unsigned int state = 0;
    int converted = _Mbrtowc(&result, &input, 1, &state, (const char*)this + 0x18);
    return converted < 0 ? (wchar_t)0xffff : result;
}
