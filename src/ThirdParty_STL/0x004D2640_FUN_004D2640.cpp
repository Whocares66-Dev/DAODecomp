namespace std {
struct ios_base {
    char pad[0x54];
    void* stream;
    ~ios_base();
    static void __cdecl _Ios_base_dtor(void*);
};
template<class C, class T, class A> struct basic_stringstream {
    ~basic_stringstream();
};
}
extern int DAT_00ADE548;
// FUNCTION: 0x004D2640
std::ios_base::~ios_base() {
    char* p = (char*)this + 0x54;
    ((std::basic_stringstream<wchar_t, void, void>*)p)->~basic_stringstream();
    *(int*)p = (int)&DAT_00ADE548;
    std::ios_base::_Ios_base_dtor(p);
}
