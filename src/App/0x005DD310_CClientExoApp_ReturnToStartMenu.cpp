// Candidate for 0x005DD310 CClientExoApp::ReturnToStartMenu. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include "GameModePregameData.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wchar_t* ptr;
    int size;
    int cap;
    wchar_t buf[8];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
};
}

extern std::wstring g_emptyString;

class Stub {
public:
    void* GetAddress_0xC();
    unsigned char GetByte_0xC();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class CCModule {
public:
    std::wstring ForScript_GetName();
};

namespace GameModePregame {
std::wstring __cdecl MakeCreditsFileName(const std::wstring& name);
}

inline GameModeData::GameModeData() {}
class __declspec(novtable) PregameDataInit : public GameModePregameData {
public:
    PregameDataInit(int showCredits) {
        unk4 = showCredits ? 62 : -1;
        popup = 0;
    }
};
class GameModeController {
public:
    void SetGameMode(int mode, int force, void* data);
};

class DADM {
public:
    void RequestOfferReset();
};

class CClientOptions {
public:
    char pad0[0x250];
};
extern CClientOptions* g_ClientOptions;

class EclipseGame {
public:
    char pad0[0x104];
    unsigned v104;
    char pad1[0x1e8 - 0x108];
    int v1e8;
    static EclipseGame* Get();
    void* GetOnlineFeatures();
    std::wstring& StrF0() { return *(std::wstring*)((char*)this + 0xf0); }
};

class IGUISystem {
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
    virtual void* vf60(int scene);
};
// The 0x00401F30 entry is a thunk to EclipseGame::Get at 0x00402CA0.
EclipseGame* FUN_00401F30();

class CClientExoApp {
public:
    char pad0[0x58];
    char pad1[0x114 - 0x58];
    GameModeController* gameModeController;
    char pad2[0x158 - 0x118];
    IGUISystem* guiSystem;

    void SetPaused(int a, int b);
    void* GetLoadingData();
    CCModule* GetModule();
    int LoadModule(std::wstring name, unsigned int a8);
    void RefreshModuleInfoList(void* list);
    void ReturnToStartMenu(int showCredits);
};

typedef void (__thiscall *VFn)(void*);
typedef void* (__thiscall *VFnGet)(void*, int);

__declspec(noinline) void* CClientExoApp::GetLoadingData() { return 0; }

// FUNCTION: 0x005DD310
void CClientExoApp::ReturnToStartMenu(int showCredits)
{
    char tmpBuf[4];
    SetPaused(0, 0);
    if (EclipseGame::Get()->v1e8 != 0) {
        void* p58 = (char*)this + 0x58;
        ECBase::ECDynArray<void*>* arr = (ECBase::ECDynArray<void*>*)((Stub*)p58)->GetAddress_0xC();
        arr->DeleteAll(false);
        RefreshModuleInfoList(arr);
        (*(VFn**)p58)[9](p58);
    }
    bool ok = false;
    unsigned n104 = EclipseGame::Get()->v104;
    if (n104 > 0) {
        EclipseGame* g = EclipseGame::Get();
        void* ld = GetLoadingData();
        *(std::wstring*)((char*)ld + 0x48) = g->StrF0();
        ok = LoadModule(EclipseGame::Get()->StrF0(), 0) == 1;
        EclipseGame::Get()->StrF0() = g_emptyString;
    }
    if (!ok) {
        if (showCredits != 0) {
            std::wstring a = GameModePregame::MakeCreditsFileName(L"dao");
            CCModule* m = GetModule();
            if (m != 0) {
                std::wstring b = GameModePregame::MakeCreditsFileName(m->ForScript_GetName());
                if (ECResMan::Manager()->HasResource(b)) {
                    a = b;
                }
            }
            void* r = guiSystem->vf60(0x3e);
            if (r != 0) {
                *(std::wstring*)((char*)r + 0xf8) = a;
            }
        }
        GameModePregameData* p = new PregameDataInit(showCredits);
        gameModeController->SetGameMode(8, 0, p);
    }
    if (FUN_00401F30() != 0 && g_ClientOptions != 0) {
        if (((Stub*)((char*)g_ClientOptions + 0x250))->GetByte_0xC() != 0) {
            EclipseGame* e = FUN_00401F30();
            char* f = (char*)e->GetOnlineFeatures() + 0x6d2c;
            if (f != 0 && f[0x20] == 0) {
                ((DADM*)f)->RequestOfferReset();
                f[0x20] = 1;
            }
        }
    }
}
