#include <windows.h>

void __cdecl operator_delete(void* p) throw();

namespace std {
    template<class T> class char_traits {};
    template<class T> class allocator {};

    class wstring {
    public:
        int unk0;
        int buf[4];
        int length;
        unsigned capacity;
        const wchar_t* c_str() const {
            return capacity >= 8 ? *(const wchar_t**)&buf[0] : (const wchar_t*)&buf[0];
        }
        ~wstring() {
            if (capacity >= 8) {
                operator_delete((void*)buf[0]);
            }
            capacity = 7;
            length = 0;
            *(unsigned short*)&buf[0] = 0;
        }
    };

    template<class C, class T> class basic_ostream {
    public:
        basic_ostream<C, T>& operator<<(long value);
    };

    template<class C, class T, class A> class basic_stringstream {
    public:
        int pad[0x15];
        basic_stringstream(int mode, int mostDerived);
        ~basic_stringstream();
        wstring str();
    };

    class ios_base {
    public:
        virtual ~ios_base() { _Ios_base_dtor(this); }
        static void __cdecl _Ios_base_dtor(void* self);
        int pad[13];
    };
}

namespace ECBase {
    class ECString {
    public:
        void Assign(const wchar_t* text);
    };
}

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

class String {
public:
    int unk0;
    int buf[4];
    int length;
    unsigned capacity;
    static void IntToText(int* value, void* out);
};

struct IntToTextFrame {
    int ssStorage[0x15];
    int iosStorage[13];
    __forceinline IntToTextFrame() {
        ((WStringStream*)ssStorage)->std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_stringstream(3, 1);
    }
    __forceinline ~IntToTextFrame() {
        ((WStringStream*)iosStorage)->~basic_stringstream();
        ((std::ios_base*)iosStorage)->std::ios_base::~ios_base();
    }
};

// FUNCTION: 0x004B1A90
void FormatUIntToWString(int* value, void* out)
{
    IntToTextFrame f;
    ((std::basic_ostream<wchar_t, std::char_traits<wchar_t> >*)&f.ssStorage[2])->operator<<(*value);
    ((ECBase::ECString*)out)->Assign(((WStringStream*)f.ssStorage)->str().c_str());
}
