// Candidate for 0x005D5290 CClientExoApp::UnloadModuleResources. Check: python tools/daocheck.py <this file>

#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

namespace ECBase {
class ECString {
    wchar_t buf[14];
public:
    __forceinline ECString(const std::wstring& s);
    __forceinline ~ECString();
    void ReplaceAll(ECString* from, ECString* to);
};
}

namespace ECResMan {
class ResMan {
public:
    void ReleaseRim(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class CTlkTable {
public:
    bool UnloadFile(const ECBase::ECString& name);
};
extern CTlkTable* g_tlkTable;



class CProjectileManager {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int flag);
};

class Stub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int flag);
    void NoOp();
};

struct RIMTreeManager {
    char pad0[0x60];
    std::wstring loadedModuleName;
};

void __cdecl operator_delete(void* p);

class CClientExoApp {
public:
    char pad0[0xc0];
    RIMTreeManager* moduleResourceManager;
    char pad1[0x104 - 0xc4];
    CProjectileManager* projectileManager;
    Stub* unk108;
    char pad2[0x110 - 0x10c];
    Stub* stub110;

    int UnloadModuleResources();
};

__forceinline void* operator new(unsigned int, void* p) { return p; }

__forceinline ECBase::ECString::ECString(const std::wstring& s) { new (buf) std::wstring(s); }
__forceinline ECBase::ECString::~ECString() { ((std::wstring*)buf)->~wstring(); }

// FUNCTION: 0x005D5290
int CClientExoApp::UnloadModuleResources()
{
    Stub* s = this->stub110;
    if (s != 0) {
        s->NoOp();
        operator_delete(s);
        this->stub110 = 0;
    }
    CProjectileManager* pm = this->projectileManager;
    if (pm != 0) {
        pm->vf2(1);
        this->projectileManager = 0;
    }
    Stub* u = this->unk108;
    if (u != 0) {
        u->vf3(1);
        this->unk108 = 0;
    }
    { std::wstring rim(L"moduleglobal.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    { std::wstring rim(L"extradesignerscripts.rim"); ECResMan::Manager()->ReleaseRim(rim); }
    RIMTreeManager* manager = this->moduleResourceManager; ECBase::ECString name(manager->loadedModuleName);
    {
        std::wstring empty(L"");
        std::wstring space(L" ");
        name.ReplaceAll((ECBase::ECString*)&space, (ECBase::ECString*)&empty);
    }
    g_tlkTable->UnloadFile(name);
    return 1;
}




