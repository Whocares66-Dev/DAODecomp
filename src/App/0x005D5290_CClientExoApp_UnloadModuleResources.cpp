// Candidate for 0x005D5290 CClientExoApp::UnloadModuleResources.
#define _interlockedbittestandset windows_interlockedbittestandset
#define _interlockedbittestandreset windows_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include <new>
#define wstring VCWString
#include "ECBase/ECString.h"
#include <vector>
#undef wstring
#include "CProjectileManager.h"
#include "StdWString.h"

#include "CTlkTable.h"
#include "RIMTreeManager.h"

extern CTlkTable* g_tlkTable;

class AppStub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int flag);
    void NoOp();
};


class CClientExoApp {
public:
    char pad0[0xc0];
    RIMTreeManager* moduleResourceManager;
    char pad1[0x104 - 0xc4];
    CProjectileManager* projectileManager;
    AppStub* unk108;
    char pad2[0x110 - 0x10c];
    AppStub* stub110;

    int UnloadModuleResources();
};

__forceinline void* operator new(unsigned int, wchar_t* p) { return p; }

// Backing storage keeps the original stack buffer and string lifetime.
struct ModuleNameStorage {
    wchar_t buffer[14];
    __forceinline ModuleNameStorage(const ECBase::ECString& value) {
        new (buffer) ECBase::ECString(value);
    }
    __forceinline ~ModuleNameStorage() {
        ((ECBase::ECString*)buffer)->~ECString();
    }
};

// FUNCTION: 0x005D5290
int CClientExoApp::UnloadModuleResources()
{
    AppStub* s = this->stub110;
    if (s != 0) {
        s->NoOp();
        ::operator delete(s);
        this->stub110 = 0;
    }
    CProjectileManager* pm = this->projectileManager;
    if (pm != 0) {
        delete pm;
        this->projectileManager = 0;
    }
    AppStub* u = this->unk108;
    if (u != 0) {
        u->vf3(1);
        this->unk108 = 0;
    }
    { ECBase::ECString rim(L"moduleglobal.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    { ECBase::ECString rim(L"extradesignerscripts.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    RIMTreeManager* manager = this->moduleResourceManager; ModuleNameStorage name(*(ECBase::ECString*)((char*)manager + 0x60));
    {
        ECBase::ECString empty(L"");
        ECBase::ECString space(L" ");
        ((ECBase::ECString*)&name)->ReplaceAll((ECBase::ECString*)&space, (ECBase::ECString*)&empty);
    }
    g_tlkTable->UnloadFile(*(ECBase::ECString*)&name);
    return 1;
}




