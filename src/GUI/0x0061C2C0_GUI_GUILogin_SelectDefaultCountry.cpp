#include <windows.h>
// Preserve the original out-of-line string cleanup and exception states.
#pragma optimize("", off)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#undef throw
#pragma optimize("", on)

class GUIISOEntry;
namespace std {

template <> class vector<GUIISOEntry*> {
public:
    vector(const vector& other);
    void _Tidy() throw();
    __forceinline ~vector() { _Tidy(); }
    int pad;
    GUIISOEntry** first;
    GUIISOEntry** last;
    GUIISOEntry** end;
    int size() const { return first ? last - first : 0; }


};
}

template<class T> __forceinline int Count(T* first, T* last) { return first == 0 ? 0 : (int)(last-first); }

class String {
public:
    ECBase::ECString ToUpperAscii();
};

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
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
    void SelectFrom(std::vector<GUIISOEntry*> list);
};
}

#pragma strict_gs_check(on)
__forceinline void GUI::GUILogin::SelectFrom(std::vector<GUIISOEntry*> list) {
    ECBase::ECString copy(*(const ECBase::ECString*)g_ClientOptions->opt118.GetAddress_0xC());
    ECBase::ECString sub = ((String*)&copy)->ToUpperAscii().CheckedSubstring(0, 2);
    int n = (list.first == 0 ? 0 : (int)(list.last - list.first));
    for (unsigned i = 0; (int)i < n; ++i) {
        GUIISOEntry** p;
        if (list.first == 0 || i >= (unsigned)(list.first == 0 ? 0 : (int)(list.last - list.first)))
            p = (GUIISOEntry**)&ECBase::ECDynArray<GUIISOEntry*>::s_default;
        else
            p = list.first + i;
        if (((ECBase::ECString*)(*p)->countryCode.GetAddress_0xC())->operator==(*(ECBase::ECString*)&sub)) {
            i200.SetValue(i);
            break;
        }
    }
}




// FUNCTION: 0x0061C2C0
void GUI::GUILogin::SelectDefaultCountry() {
    i200.SetValue(0);
    SelectFrom(*(const std::vector<GUIISOEntry*>*)((Stub*)&d2c4)->GetAddress_0xC());
}
