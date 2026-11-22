#include <windows.h>
#define STDWSTRING_GS_BUFFER
#include "StdWString.h"
#define wstring VCWString
#include "ECBase/ECString.h"
#undef wstring

// Keep the independent verified headers' legacy STL declarations separate.
namespace TlkStd { using namespace std; }
#define std TlkStd
#define ECString TlkECString
#define Stub TlkStub
#include "CTlkTable.h"
#undef Stub
#undef ECString
#undef std

#define std ProjectileStd
#define CClientExoApp ProjectileClientExoApp
#define _invalid_parameter_noinfo ProjectileInvalidParameter
#include "CProjectileManager.h"
#undef _invalid_parameter_noinfo
#undef CClientExoApp
#undef std

namespace ECResMan {
class ResMan {
public:
    void LoadRim(const ECBase::ECString& name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* __cdecl Manager();
}

class Stub {
public:
    bool ReturnTrue();
};

class GraphicsDriver {
public:
    char pad0[1];
    GraphicsDriver();
};

class ModuleResourceManager {
public:
    char pad0[0x60];
    std::wstring loadedModuleName;
};

extern CTlkTable* g_tlkTable;


class GroupHostility {
public:
    char pad0[4];
    GroupHostility();
};

class CClientExoApp {
public:
    char pad0[0xc0];
    ModuleResourceManager* moduleResourceManager;
    char pad1[0x104 - 0xc4];
    CProjectileManager* projectileManager;
    char pad2[0x110 - 0x108];
    GraphicsDriver* unk110;
    char pad3[0x1b0 - 0x114];
    GroupHostility* groupHostility;

    int LoadModuleResources(int a1);
};

void* operator_new(unsigned int size);

// Retain the legacy out-of-line string lifetime while exposing the verified view.
template<class T> struct HeaderStringValue {
    T value;
    __forceinline HeaderStringValue(const wchar_t* text) : value(text) {}
    __forceinline HeaderStringValue(const T& text) : value(text) {}
    __forceinline ECBase::ECString* view() const { return (ECBase::ECString*)&value; }
};

// FUNCTION: 0x005D5080
int CClientExoApp::LoadModuleResources(int a1)
{
    int m1 = -1;
    if (this->unk110 == 0) {
        ((Stub*)this)->ReturnTrue();
        this->unk110 = new GraphicsDriver();
    }
    if (this->projectileManager == 0) {
        this->projectileManager = new CProjectileManager();
    }
    if (this->groupHostility == 0) {
        this->groupHostility = new GroupHostility();
    }
    ModuleResourceManager* manager = this->moduleResourceManager; HeaderStringValue<std::wstring> moduleName(manager->loadedModuleName);
    {
        moduleName.view()->ReplaceAll(HeaderStringValue<std::wstring>(L" ").view(), HeaderStringValue<std::wstring>(L"").view());
    }
    g_tlkTable->LoadTables((void*)&moduleName);
    {
        ECResMan::Manager()->LoadRim(*HeaderStringValue<std::wstring>(L"moduleglobal.rim").view(), false, 0, 0, m1, m1, m1);
    }
    {
        ECResMan::Manager()->LoadRim(*HeaderStringValue<std::wstring>(L"extradesignerscripts.rim").view(), false, 0, 0, m1, m1, m1);
    }
    return 1;
}


