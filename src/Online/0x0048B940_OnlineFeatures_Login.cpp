void __cdecl operator delete(void*) throw();
// Candidate for 0x0048B940 OnlineFeatures::Login. Check: python tools/daocheck.py <this file>

#include <windows.h>


namespace std {
struct wstring {
    int pad0;
    int bx[4];
    int size;
    unsigned int cap;
    const wchar_t* c_str() const {
        return cap >= 0x10 ? (const wchar_t*)bx[0] : (const wchar_t*)&bx[0];
    }
    ~wstring() {
        if (cap >= 0x10) ::operator delete((void*)bx[0]);
        cap = 0xf;
        size = 0;
        *(char*)&bx[0] = 0;
    }
};
}

class OnlineSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int arg);
    char pad[0xC];
};

class ECObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(const wchar_t* a);
    virtual void vf50(const wchar_t* a, const wchar_t* b, bool c);
};

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int a, int b, int c);
};
}

class ClientGuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUILogin* vf60(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    ClientGuiSystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class OnlineSettingStore {
public:
    int pad0;
    int FUN_004C1090(void* key, int def);
    std::wstring FUN_004C3AE0();
};

extern int DAT_00AEB520;
extern int DAT_00AEB524;

ECObject* FUN_0041E260();

class OnlineFeatures {
public:
    void BeginConnect();
    bool SelectProfileForAccount();
    void Login();
private:
    char pad0[0x74];
    OnlineSub subA;
    char pad1[0xDC - 0x84];
    unsigned char unkDC;
    unsigned char unkDD;
    char pad2[0xE3 - 0xDE];
    unsigned char unkE3;
    unsigned char unkE4;
    char pad3[0x6B94 - 0xE5];
    OnlineSettingStore st6B94;
    char pad4[0x6BA8 - 0x6B98];
    unsigned int unk6BA8;
    char pad5[0x6BB0 - 0x6BAC];
    OnlineSettingStore st6BB0;
    char pad6[0x6BC4 - 0x6BB4];
    int unk6BC4;
    char pad7[0x6BE8 - 0x6BC8];
    OnlineSettingStore st6BE8;
    char pad8[0x6BFC - 0x6BEC];
    int unk6BFC;
};

// FUNCTION: 0x0048B940
void OnlineFeatures::Login()
{
    if (unkDC == 1) {
        if (unkDD != 0) return;
        if (unk6BFC == 0) {
            if (unk6BA8 < 6 || unk6BA8 > 0x40 || unk6BC4 == 0) goto fail;
            if (st6B94.FUN_004C1090(&DAT_00AEB524, 0) < 0) goto fail;
            if (st6B94.FUN_004C1090(&DAT_00AEB520, 0) >= 0) goto success;
        fail:
            {
                subA.vf54(0);
                if (g_clientExoApp != 0) {
                    ClientGuiSystem* gs = g_clientExoApp->guiSystem;
                    if (gs != 0) {
                        GUI::GUILogin* login = gs->vf60(0x27);
                        if (login != 0) {
                            login->ShowErrorResult(0x7a, 0, 0);
                            return;
                        }
                    }
                }
            }
        success:
            SelectProfileForAccount();
            ECObject* p = FUN_0041E260();
            p->vf50(st6B94.FUN_004C3AE0().c_str(), st6BB0.FUN_004C3AE0().c_str(), true);
        } else {
            ECObject* p = FUN_0041E260();
            p->vf4C(st6BE8.FUN_004C3AE0().c_str());
        }
    } else {
        unkE3 = 1;
        unkE4 = 1;
        BeginConnect();
    }
}

