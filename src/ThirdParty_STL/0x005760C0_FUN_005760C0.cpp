namespace std {
template<class T> struct char_traits {};
template<class T, class Traits> class basic_streambuf {
public:
    void _Init();
};
template<class T, class Traits> class basic_filebuf : public basic_streambuf<T, Traits> {
    char pad[0x3c];
    void* unk3C;
public:
    void FUN_005760C0(void*);
};
}
extern void* __cdecl FUN_00575F30(void*);
// Opens a backing object and initializes the stream buffer when it succeeds.
// FUNCTION: 0x005760C0
void std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >::FUN_005760C0(void* arg)
{
    void* p = FUN_00575F30(arg);
    if ((*(bool (__thiscall ***)(void*))p)[1](p)) {
        unk3C = 0;
    } else {
        unk3C = p;
        _Init();
    }
}
