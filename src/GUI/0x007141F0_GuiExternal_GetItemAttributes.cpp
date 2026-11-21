#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* ptr;
        int buf[4];
    } bx;
    unsigned int mysize;
    unsigned int myres;
    ~wstring();
    const wchar_t* c_str() const { return myres >= 8 ? bx.ptr : (const wchar_t*)bx.buf; }
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    void* GetAddress_0xC();
    unsigned char GetByte_0xC();
};

class LocString {
public:
    void* GetText();
};

class CItem {
public:
    unsigned int GetEquippableSlots();
};

struct CCItemDescription {
    unsigned char kind;
    int unk4;
    std::wstring text;
    unsigned char f24;
    unsigned char f25;
    unsigned char f26;
};

class CCItem {
public:
    CCItemDescription GetDescription();
    unsigned int GetRuneSlotMask();
    unsigned int GetRuneSlotCount();
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class GuiMovieView;

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        int str;
        unsigned char flag;
    };
    GFxValue() : type(0) {}
    __forceinline void SetBool(unsigned char b) { type = 2; flag = b; }
    __forceinline void SetString(const wchar_t* s) { type = 5; str = (int)s; }
};

class GuiMovieView {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void InvokeMethod(int a, const char* name, int b, GFxValue* args, int nargs, int c);  // slot 0x34/4 = 13
    int pad4;
    RefObj* refObj8;
};

class Ptr {
public:
    GuiMovieView* p;
    ~Ptr() {
        if (p) p->refObj8->fn4(p, 0);
    }
};

class GuiMovie {
public:
    Ptr GetMovieView();
};

struct GuiItemRef {
    int pad0[2];
    double value;
};

class GuiExternal {
public:
    static void GetItemAttributes(GuiMovie* movie, const GuiItemRef* ref);
};

template <class T>
__forceinline static T* At(void* base, int off) {
    return (T*)((char*)base + off);
}

// FUNCTION: 0x007141F0
void GuiExternal::GetItemAttributes(GuiMovie* movie, const GuiItemRef* ref) {
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById((unsigned int)ref->value);
    if (item) {
        GFxValue args[17];
        unsigned int u0 = (unsigned int)At<SmartData::Attribute>(item, 0x4)->Get();
        args[0].number = (double)u0;
        args[0].type = 3;
        args[1].SetString(At<std::wstring>(item, 0xB8)->c_str());
        std::wstring* w2 = (std::wstring*)((LocString*)At<Stub>(item, 0xD4)->GetAddress_0xC())->GetText();
        args[2].SetString(w2->c_str());
        {
            args[3].SetString(((std::wstring*)((LocString*)&item->GetDescription())->GetText())->c_str());
        }
        args[4].SetString(At<std::wstring>(item, 0x48C)->c_str());
        unsigned short bi = *At<unsigned short>(item, 0x464);
        args[5].number = (double)bi;
        args[5].type = 3;
        unsigned int es = At<CItem>(item, 0x440)->GetEquippableSlots();
        args[6].number = (double)es;
        args[6].type = 3;
        int ss = At<SmartData::Attribute>(item, 0x5F0)->Get();
        args[7].number = (double)ss;
        args[7].type = 3;
        unsigned int ab = (unsigned int)At<SmartData::Attribute>(item, 0x660)->Get();
        args[8].number = (double)ab;
        args[8].type = 3;
        int cost = At<SmartData::Attribute>(item, 0x5A8)->Get();
        args[9].number = (double)cost;
        args[9].type = 3;
        unsigned int sf = (unsigned int)At<SmartData::Attribute>(item, 0x5C0)->Get();
        args[10].number = (double)sf;
        args[10].type = 3;
        args[11].SetBool(At<SmartData::Attribute>(item, 0x5E0)->Get() != 0);
        unsigned int rc = item->GetRuneSlotCount();
        args[12].number = (double)rc;
        args[12].type = 3;
        unsigned int rm = item->GetRuneSlotMask();
        *(volatile double*)&args[13].number = (double)rm;
        args[13].type = 3;
        args[14].SetBool(At<Stub>(item, 0x620)->GetByte_0xC());
        args[15].SetBool(At<Stub>(item, 0x630)->GetByte_0xC());
        args[16].SetBool(At<Stub>(item, 0x640)->GetByte_0xC());
        movie->GetMovieView().p->InvokeMethod(5, "_root.ReturnedItemAttributes", 0, args, 0x11, 1);
    }
}
