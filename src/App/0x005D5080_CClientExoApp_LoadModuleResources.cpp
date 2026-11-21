#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const wchar_t* s) : std::wstring(s) {}
    ECString(const std::wstring& s) : std::wstring(s) {}
    void ReplaceAll(const ECString& from, const ECString& to);
};
}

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

class CTlkTable {
public:
    bool LoadTables(const ECBase::ECString* name);
};
extern CTlkTable* g_tlkTable;

class CProjectileManager {
public:
    char pad0[0x3c];
    CProjectileManager();
};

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
    ModuleResourceManager* manager = this->moduleResourceManager; ECBase::ECString moduleName(manager->loadedModuleName);
    {
        moduleName.ReplaceAll(ECBase::ECString(L" "), ECBase::ECString(L""));
    }
    g_tlkTable->LoadTables(&moduleName);
    {
        ECResMan::Manager()->LoadRim(ECBase::ECString(L"moduleglobal.rim"), false, 0, 0, m1, m1, m1);
    }
    {
        ECResMan::Manager()->LoadRim(ECBase::ECString(L"extradesignerscripts.rim"), false, 0, 0, m1, m1, m1);
    }
    return 1;
}


