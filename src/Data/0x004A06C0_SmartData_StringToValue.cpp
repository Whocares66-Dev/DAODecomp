#include <windows.h>

namespace std {
    template<class T> class char_traits {};
    template<class T> class allocator {};
    template<class C, class T> class basic_istream {
    public:
        basic_istream<C, T>& operator>>(short& value);
    };
    template<class C, class T, class A> class basic_stringstream {
    public:
        int pad[0x15];
        basic_stringstream(int mode, int mostDerived);
        ~basic_stringstream();
    };
    class ios_base {
    public:
        virtual ~ios_base() { _Ios_base_dtor(this); }
        static void __cdecl _Ios_base_dtor(void* self);
        int pad[13];
    };
}

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

class String {
public:
    int unk0;
    int buf[4];
    int length;
    unsigned capacity;
    void FUN_004C4BC0(void* stream);
};

class SmartData {
public:
    template<class T> static void StringToValue(void* text, T* value);
};

struct StringToValueFrame {
    int ssStorage[0x15];
    int iosStorage[13];
    __forceinline StringToValueFrame() {
        ((WStringStream*)ssStorage)->std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_stringstream(3, 1);
    }
    __forceinline ~StringToValueFrame() {
        ((WStringStream*)iosStorage)->~basic_stringstream();
        ((std::ios_base*)iosStorage)->std::ios_base::~ios_base();
    }
};

// FUNCTION: 0x004A06C0
template<> void SmartData::StringToValue<short>(void* text, short* value)
{
    StringToValueFrame f;
    ((String*)text)->FUN_004C4BC0(&f.ssStorage[2]);
    ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)f.ssStorage)->operator>>(*value);
}
