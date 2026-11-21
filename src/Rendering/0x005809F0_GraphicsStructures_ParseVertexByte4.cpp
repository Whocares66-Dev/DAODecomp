#include <windows.h>
namespace std {
template<class C> struct char_traits {};
template<class C> struct allocator {};
class ios_base { public: void clear(int, bool); ~ios_base(); int pad[0x22]; };
template<class C, class T> class basic_ios : public ios_base {};
template<class C, class T> class basic_istream : virtual public basic_ios<C,T> { public: void get(C&); void operator>>(unsigned short&); };
template<class C, class T> class basic_ostream {};
template<class C, class T, class A> class basic_stringstream : public ios_base { public: basic_stringstream(); };
template<class C, class T> basic_ostream<C,T>& operator<<(basic_ostream<C,T>&, const C*);
}
unsigned char __fastcall FUN_004D29D0(std::basic_istream<wchar_t, std::char_traits<wchar_t> >*);
int __fastcall FUN_004D29C0(std::basic_istream<wchar_t, std::char_traits<wchar_t> >*);
int __cdecl isdigit(int);
namespace GraphicsStructures {
// FUNCTION: 0x005809F0
int __cdecl ParseVertexByte4(void* volatile text, void* out) {
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    std::basic_ios<wchar_t,std::char_traits<wchar_t> >* ios = (std::basic_istream<wchar_t,std::char_traits<wchar_t> >*)&ss;
    int state = *(void**)((char*)ios + 0x28) ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::basic_ostream<wchar_t, std::char_traits<wchar_t> >*)((char*)&ss+8), (const wchar_t*)text);
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* stream = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss;
    int count = 0;
    for (;;) {
        while (FUN_004D29D0(stream) == 0) {
            if (isdigit(FUN_004D29C0(stream)) || (short)FUN_004D29C0(stream) == 0x2e) break;
            wchar_t ch; stream->get(ch);
        }
        if (FUN_004D29D0(stream) == 1) return count * 4;
        int i = 0;
        do { unsigned short v; *stream >> v; ((unsigned char*)out)[count * 4 + i] = (unsigned char)v; i++; } while (i < 4);
        count++;
    }
}
}


