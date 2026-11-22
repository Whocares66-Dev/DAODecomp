namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void append(const wchar_t* s);
};
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    ~vector();
};
template<class C, class T, class A> class basic_stringstream {
public:
    int pad[0x88 / 4];
    basic_stringstream();
    ~basic_stringstream();
};
}

extern const wchar_t DAT_00AF0CA4[];
extern const wchar_t DAT_00B2B224[];
extern const wchar_t DAT_00B2B22C[];
extern const wchar_t DAT_00B2B1F0[];
extern const wchar_t DAT_00B2B1B8[];
extern int DAT_00AF046C;

namespace ECBase {
class ECString {
public:
    void Split(const wchar_t* delims, void* out);
    bool operator==(unsigned short* text);
    int pad[7];
    ECString(const char*, unsigned int);
    ~ECString();
};
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

class Resources {
public:
    void* resource;
    ~Resources();
    int Size();
    void* Data();
    void Release();
    static Resources Find(std::wstring* name, int type);
};

class WideStringStream {
public:
    void* ResetWideStringStream(std::wstring s);
};

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5(void* stream, int flag);
    static void* Get();
};
const wchar_t* ExecuteFile(const wchar_t* args);
}

// FUNCTION: 0x00844640
namespace Console {
const wchar_t* ExecuteFile(const wchar_t* args)
{
    union { unsigned int quiet; unsigned char quietByte; };
    std::wstring src(args);
    std::vector<std::wstring> parts(0);
    ((ECBase::ECString*)&src)->Split(DAT_00AF0CA4, &parts);
    std::wstring* first = parts.first;
    if (first != 0) {
        unsigned int n = parts.last - first;
        if (n != 0) {
            std::wstring* p = (n > 0) ? first : &ECBase::ECDynArray<ECBase::ECString>::s_default;
            std::wstring name(*p);
            name.append(DAT_00B2B22C);
            quietByte = 0;
            if (parts.first != 0 && (n = parts.last - parts.first) > 1) {
                std::wstring arg(*((Core*)&parts)->VectorAtOrEmpty<std::wstring>(1));
                if (((ECBase::ECString*)&arg)->operator==((unsigned short*)DAT_00B2B224)) {
                    quietByte = 1;
                }
            }
            Resources res = Resources::Find(&name, DAT_00AF046C);
            if (res.resource != 0) {
                ECBase::ECString text((const char*)res.Data(), res.Size());
                std::basic_stringstream<wchar_t, int, int> ss;
                ((WideStringStream*)&ss)->ResetWideStringStream(*(std::wstring*)&text);
                ((::Console::Console*)::Console::Console::Get())->vfunction5(&ss, quiet);
                return DAT_00B2B1F0;
            }
        }
    }
    return DAT_00B2B1B8;
}
}


