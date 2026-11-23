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
#include "StdWString.h"

// These published headers contain independent compatibility declarations.
namespace TlkStd { using namespace std; }
#define std TlkStd
#define ECBase TlkBase
#define Messages TlkMessages
#include "CTlkTable.h"
#undef Messages
#undef ECBase
#undef std

// Reuse the message base brought in by CTlkTable's canonical RimLoadedMessage.
namespace RimMessages { typedef TlkMessages::GameMessage GameMessage; }
#define std RimStd
#define ECBase RimBase
#define Messages RimMessages
#define RimLoadedMessage TreeRimLoadedMessage
#define RimUnloadedMessage TreeRimUnloadedMessage
#include "RIMTreeManager.h"
#undef RimUnloadedMessage
#undef RimLoadedMessage
#undef Messages
#undef ECBase
#undef std

namespace ProjectileStd { using ::std::pair; }
#define std ProjectileStd
#define ECBase ProjectileBase
#define Core ProjectileCore
#define CClientExoApp ProjectileClientExoApp
#define _invalid_parameter_noinfo projectile_invalid_parameter_noinfo
#include "CProjectileManager.h"
#undef CClientExoApp
#undef Core
#undef ECBase
#undef std

namespace ECResMan {
class ResMan {
public:
    void ReleaseRim(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

extern CTlkTable* g_tlkTable;

class AppStub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int flag);
    void NoOp();
};

void __cdecl operator_delete(void* p);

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
    __forceinline ModuleNameStorage(const std::wstring& value) {
        new (buffer) std::wstring(value);
    }
    __forceinline ~ModuleNameStorage() {
        ((std::wstring*)buffer)->~wstring();
    }
};

// FUNCTION: 0x005D5290
int CClientExoApp::UnloadModuleResources()
{
    AppStub* s = this->stub110;
    if (s != 0) {
        s->NoOp();
        operator_delete(s);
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
    { std::wstring rim(L"moduleglobal.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    { std::wstring rim(L"extradesignerscripts.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    RIMTreeManager* manager = this->moduleResourceManager; ModuleNameStorage name(*(std::wstring*)((char*)manager + 0x60));
    {
        std::wstring empty(L"");
        std::wstring space(L" ");
        ((ECBase::ECString*)&name)->ReplaceAll((ECBase::ECString*)&space, (ECBase::ECString*)&empty);
    }
    g_tlkTable->UnloadFile(*(TlkBase::ECString*)&name);
    return 1;
}




