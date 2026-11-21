#include <windows.h>

namespace std {
template<class T> struct char_traits;
template<class T> class allocator;

class wstring {
public:
    char pad[0x1c];
    wstring() {}
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};

class ios_base {
public:
    int unk0;
    ~ios_base();
};

template<class C, class T>
class basic_istream {
public:
    basic_istream& operator>>(float& v);
};

template<class C, class T, class A>
class basic_stringstream : public ios_base {
public:

    int pad[(0x88 - 4) / 4];
    basic_stringstream();
    ~basic_stringstream() {}
};
}

namespace ECBase {
class ECString {
public:
    char pad[0x1c];
    __forceinline ECString(const char* s, unsigned int n) { Assign(s, n); }
    ~ECString();
    void Assign(const char* s, unsigned int n);
};
}

extern int DAT_00AF046C;

class Resources {
public:
    void* resource;

    static Resources Find(void* name, int type);
    void* Data();
    int Size();
    ~Resources();
};

namespace WideStringStream {
class WideStringStream {
public:
    void* ResetWideStringStream(std::wstring s);
};
}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x160 / 4];
    float irradianceRed[16];
    float irradianceGreen[16];
    float irradianceBlue[16];
    bool LoadIrradianceFile(void* fileName);
};
}

// FUNCTION: 0x0055FCB0
bool GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadIrradianceFile(void* fileName)
{
    Resources res = Resources::Find(fileName, DAT_00AF046C);
    if (res.resource != 0) {
        void* data = res.Data();
        int size = res.Size();
        ECBase::ECString str((const char*)data, size);
        std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
        ((WideStringStream::WideStringStream*)&ss)->ResetWideStringStream(std::wstring((std::wstring&)str));
        float* p = irradianceRed;
        int n = 16;
        do {
            ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >&)ss) >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceGreen;
        n = 16;
        do {
            ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >&)ss) >> *p;
            ++p;
        } while (--n != 0);
        p = irradianceBlue;
        n = 16;
        do {
            ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >&)ss) >> *p;
            ++p;
        } while (--n != 0);
        return true;
    }
    return false;
}


