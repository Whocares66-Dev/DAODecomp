namespace std {
template<class T> class char_traits {};
template<class T> class allocator {};
class ios_base {
public:
    int pad[21];
    int vftable;
    static void __cdecl _Ios_base_dtor(void* self);
    ~ios_base();
};
template<class C, class T, class A> class basic_stringstream {
public:
    int vftable;
    ~basic_stringstream();
};
}
std::ios_base::~ios_base() {
    std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >* p = (std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >*)((char*)this + 0x54);
    p->~basic_stringstream();
    p->vftable = 0x00ADE548;
    _Ios_base_dtor(p);
}
// FUNCTION: 0x004E1E60 std::ios_base::~ios_base

