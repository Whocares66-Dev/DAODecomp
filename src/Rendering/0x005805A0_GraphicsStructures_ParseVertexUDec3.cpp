// Candidate for 0x005805A0 GraphicsStructures::ParseVertexUDec3.

namespace std {
template<class C> struct char_traits {};
template<class C> class allocator {};
class ios_base {
public:
    void clear(int state, bool reraise);
    ~ios_base();
};
template<class C, class T> class basic_ostream { char pad[0x80]; };
template<class C, class T> basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const C* text);
template<class C, class T> class basic_istream : public ios_base {
public:
    char FUN_004D29D0();
    int FUN_004D29C0();
    void get(wchar_t& c);
    void operator>>(int& value);
};
template<class C, class T, class A> class basic_stringstream : public basic_istream<C, T> {
public:
    basic_stringstream();
    int pad[0x22];
};
}

int __cdecl isdigit(int c);

// FUNCTION: 0x005805A0
int __cdecl ParseVertexUDec3(void* text, void* out)
{
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    std::ios_base* ios = (std::ios_base*)((char*)&ss + ((int*)*(void**)&ss)[1]);
    int st = *(int*)((char*)ios + 0x28);
    int state = st ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::basic_ostream<wchar_t, std::char_traits<wchar_t> >*)((char*)&ss + 8), (const wchar_t*)text);
    int count = 0;
    for (;;) {
        if (ss.FUN_004D29D0() == 0) {
            do {
                if (isdigit(ss.FUN_004D29C0()) != 0 || (wchar_t)ss.FUN_004D29C0() == L'.') break;
                wchar_t ch;
                ss.get(ch);
            } while (ss.FUN_004D29D0() == 0);
        }
        if (ss.FUN_004D29D0() == 1) {
            return count * 4;
        }
        int p = 0, q = 0, r = 0;
        ss >> p;
        ss >> q;
        ss >> r;
        ((int*)out)[count] = ((((r & 0x3ff) << 10) | (q & 0x3ff)) << 10) | (p & 0x3ff);
        count++;
    }
}
