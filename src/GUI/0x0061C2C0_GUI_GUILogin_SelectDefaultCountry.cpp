#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    wstring substr(unsigned pos, unsigned n);
};
template <class T> class vector {
public:
    vector(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad;
    T* first;
    T* last;
    T* end;
    int size() const { return first ? last - first : 0; }


};
}

template<class T> __forceinline int Count(T* first, T* last) { return first == 0 ? 0 : (int)(last-first); }

class String {
public:
    std::wstring ToUpperAscii();
};

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
template <class T> class ECDynArray {
public:
    static T s_default;
};
}

class GUIISOEntry {
public:
    int pad0[0x58 / 4];
    Stub countryCode;
};

class AttrInt {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetValue(int v);
};

class CClientOptions {
public:
    int pad0[0x118 / 4];
    Stub opt118;
};
extern CClientOptions* g_ClientOptions;

namespace GUI {
class GUILogin {
public:
    int pad0[0x200 / 4];
    AttrInt i200;
    int pad1[(0x2c4 - 0x204) / 4];
    int d2c4[0x0c / 4];
    void SelectDefaultCountry();
};
}

// FUNCTION: 0x0061C2C0
void GUI::GUILogin::SelectDefaultCountry() {
    i200.SetValue(0);
    std::vector<GUIISOEntry*> list(((Stub*)&d2c4)->GetAddress_0xC());
    std::wstring copy(*(const std::wstring*)g_ClientOptions->opt118.GetAddress_0xC());
    std::wstring sub = ((String*)&copy)->ToUpperAscii().substr(0, 2);
    int n = Count(list.first, list.last);
    for (unsigned i = 0; (int)i < n; ++i) {
        GUIISOEntry** p;
        if (list.first == 0 || i >= (unsigned)Count(list.first, list.last))
            p = (GUIISOEntry**)&ECBase::ECDynArray<GUIISOEntry*>::s_default;
        else
            p = list.first + i;
        if (((ECBase::ECString*)(*p)->countryCode.GetAddress_0xC())->operator==(*(ECBase::ECString*)&sub)) {
            i200.SetValue(i);
            break;
        }
    }
}

