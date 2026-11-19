// Candidate for 0x005802C0 GraphicsStructures::ParseIndexList.

namespace std {
template<class C> struct char_traits { };
template<class C> struct allocator { };

class ios_base {
public:
    int pad0[10];
    int unk28;
    int pad1[23];
    ~ios_base();
    void clear(int state, bool reraise);
};

template<class C, class T> class basic_ostream {
public:
    int pad[1];
};

template<class C, class T> class basic_istream {
public:
    void get(C* c);
    basic_istream& operator>>(unsigned short& v);
    basic_istream& operator>>(unsigned int& v);
};

template<class C, class T, class A> class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    int FUN_004D29D0();
    int FUN_004D29C0();
};

template<class C, class T> basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const C* text);
}

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;
typedef std::basic_istream<wchar_t, std::char_traits<wchar_t> > WIStream;
typedef std::basic_ostream<wchar_t, std::char_traits<wchar_t> > WOStream;

int isdigit(int c);

// FUNCTION: 0x005802C0
int __cdecl ParseIndexList(const wchar_t* text, int indexType, void* out)
{
    WStringStream ss;
    int* vb = *(int**)&ss;
    std::ios_base* ios = (std::ios_base*)((char*)&ss + vb[1]);
    int state = ios->unk28 != 0 ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(WOStream*)((char*)&ss + 8), text);
    int n = 0;

    for (;;) {
        char c = (char)ss.FUN_004D29D0();
        while (c == 0) {
            int d = isdigit(ss.FUN_004D29C0());
            if (d != 0) break;
            wchar_t ch;
            ((WIStream*)&ss)->get(&ch);
            c = (char)ss.FUN_004D29D0();
        }
        c = (char)ss.FUN_004D29D0();
        if (c == 1) {
            n = n * ((indexType != 0) ? 4 : 2);
            return n;
        }
        if (indexType == 0) {
            unsigned short v;
            ((WIStream*)&ss)->operator>>(v);
            ((unsigned short*)out)[n] = v;
            n = n + 1;
        } else {
            if (indexType == 1) {
                unsigned int u;
                ((WIStream*)&ss)->operator>>(u);
                ((unsigned int*)out)[n] = u;
            }
            n = n + 1;
        }
    }
}
