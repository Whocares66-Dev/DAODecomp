#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <ECBase/ECString.h>
#define STDWSTRING_H
#define LOCSTRING_DTOR
#include <PopupData.h>
#pragma inline_depth(0)
__forceinline LocString::~LocString() {}
#pragma inline_depth(255)

// Character storage preserves the original /GS local ordering.
class PopupStorage {
public:
    char storage[sizeof(PopupData)];
    __forceinline PopupStorage() { ((PopupData*)storage)->PopupData::PopupData(); }
    __forceinline ~PopupStorage() { ((PopupData*)storage)->~PopupData(); }
};

namespace ATL {
template<int N> class CA2WEX {
public:
    wchar_t* psz;
    wchar_t buf[N / 2];
    CA2WEX(const char* s);
    __forceinline ~CA2WEX() { if (psz != buf) free(psz); }
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class VObj {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    virtual void* vf28();
    virtual void* vf2C();
    virtual void* vf30();
    virtual void* vf34();
    virtual void* vf38();
    virtual void* vf3C();
    virtual void* vf40();
    virtual void* vf44();
    virtual void* vf48();
    virtual void* vf4C();
    virtual void* vf50();
    virtual void* vf54();
    virtual void* vf58();
    virtual void* vf5C();
    virtual void* vf60();
    virtual void* vf64();
    virtual void* vf68();
    void FUN_0041E010(void* buf);
};

#define AS(p) ((VObj*)(p))

VObj* FUN_0041E250();
VObj* FUN_0041E260();
int FUN_00A1D750(void* a, void (*cb)(void*, int, void*, void*), void* c);
void FUN_00A1D890(int a, void* b, void* c);
void FUN_00A1D8D0(int a, void* b, void* c);

class Core {
public:
    template<class T> void VectorClear(char c);
};

class LockerManager {
public:
    int unk0;
    int unk4;
    void* name8;
    char pad0c[0x0c];
    int unk18;
    int unk1c;
    int unk20;
    char pad24[0x40];
    char pad64[0x80];
    char pad_e4[0x8e4 - 0xe4];
    int unk8e4;
    char pad8e8[0x29a4 - 0x8e8];
    Core list29a4;
    char pad29a5[0x0f];
    bool flag29b4;
    bool flag29b5;

    bool Connect();
    static void __cdecl StaticLockerCallback(void* handle, int event, void* fileName, void* locker);
};

#pragma strict_gs_check(on)
#pragma inline_depth(1)
// FUNCTION: 0x004970A0
bool LockerManager::Connect()
{
    char buf[100];
    if (unk20 != 0) {
        return false;
    }
    if (!(unk18 != 0 && (unsigned)unk18 <= 0x100 && FUN_0041E250() != 0 &&
            FUN_0041E250()->vf48() != 0 &&
            AS(FUN_0041E250()->vf48())->vf28() != 0 &&
            FUN_0041E250()->vf54() != 0)) {
        GUI::DragonAgeGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            ECBase::ECString msg(*(ECBase::ECString*)LocString(0x5fe95).GetText());
            PopupStorage popupStorage;
            PopupData& pd = *(PopupData*)popupStorage.storage;
            pd.first.AssignText((const wchar_t*)&msg);
            *(unsigned char*)&pd.pad138 = false;
            pd.locs28[0].SetStringId(0x4f76b);
            ((ECBase::ECString&)pd.slots[0]).Assign(L"GUI.DialogBoxClosed");
            gs->ShowPopup(&pd);
        }
        return false;
    }
    char* name = (char*)AS(AS(FUN_0041E250()->vf48())->vf28())->vf04();
    AS(FUN_0041E250()->vf54())->FUN_0041E010(buf);
    strncpy(pad64, (char*)AS(FUN_0041E260()->vf68()), 0x80);
    strncpy(pad24, name, 0x40);
    void* pv;
    if ((unsigned)unk1c >= 8) {
        pv = name8;
    } else {
        pv = (void*)&name8;
    }
    ATL::CA2WEX<128> conv((const char*)pv);
    int h = FUN_00A1D750(conv.psz, StaticLockerCallback, &unk20);
    unk20 = h;
    unk8e4 = -1;
    FUN_00A1D890(h, pad64, pad24);
    list29a4.VectorClear<void*>(0);
    flag29b4 = false;
    flag29b5 = false;
    FUN_00A1D8D0(unk20, pad24, buf);
    return true;
}
