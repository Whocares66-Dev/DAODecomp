// best attempt, score 16 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 16, all from names). NAME: 0x004C3420 std::operator+ cannot be right as a member: the original calls it with lhs in ecx and only 2 stack args (hidden result ptr + rhs), i.e. a thiscall member shape of std::wstring::operator+(const wchar_t*); the library calls it a free std::operator+. Declared as wstring::operator+ (const wchar_t*) and it trips the name check on 4 call sites. 0x004C3360 is fine as wstring::operator+(const ECString&). Shape: switch(level){case 2: Assign(L"high"); default: Assign(L"medium");} and g_clientExoApp->moduleResourceManager loaded into a local before the null test.
#include <windows.h>
#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline

class ModuleResourceManager {
public:
    void SwitchTextureQuality(int oldQuality, int newQuality);
};

class AddInsManager {
public:
    void SetTextureQualitySources(int quality);
};

class CClientExoApp {
public:
    char pad0[0xc0];
    ModuleResourceManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;
extern int g_resourceSourceSkipNames;

// Member-call view for the LTCG concatenation entry points.
class StringConcat {
public:
    std::wstring FUN_004C3420(const wchar_t*) const;
    std::wstring FUN_004C3360(const ECBase::ECString&) const;
};

namespace ECResMan {
class ResMan {
public:
    bool ReleaseSource(std::wstring& name);
    void AddSource(std::wstring& name, bool flag, int size, void* skip, int p, int u10, int u12);
};
ResMan* Manager();
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    bool Add(std::wstring& name, std::wstring& path);
    bool Remove(std::wstring& name);
};
}

class EclipseGame {
public:
    int level;                    // +0x00
    char pad4[0x14];
    int unk18;
    char pad1[4];
    ECBase::ECString& TextureQualityName() { return *(ECBase::ECString*)pad4; }
    std::wstring str20;           // +0x20
    AddInsManager* GetAddInManager();
    void SetTextureQuality(int level);
};

#pragma inline_depth(0)
// FUNCTION: 0x00402E30
void EclipseGame::SetTextureQuality(int level)
{
    int old = this->level;
    if (old != level) {
        if (unk18 != 0) {
            {
                std::wstring s(L"PATCH_TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                std::wstring s(L"TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                std::wstring s(L"PATCH_TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
            {
                std::wstring s(L"TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
        }
        this->level = level;
        switch (level) {
        case 2:
            ((ECBase::ECString*)pad4)->Assign(L"high");
            break;
        default:
            ((ECBase::ECString*)pad4)->Assign(L"medium");
            break;
        }
        {
            std::wstring s(L"PATCH_TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s, ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20).FUN_004C3420(L"packages\\core\\textures\\patch_")).FUN_004C3360(*reinterpret_cast<ECBase::ECString*>(pad4))).FUN_004C3420(L"\\"));
        }
        {
            std::wstring s(L"TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s, ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20).FUN_004C3420(L"packages\\core\\textures\\")).FUN_004C3360(*reinterpret_cast<ECBase::ECString*>(pad4))).FUN_004C3420(L"\\"));
        }
        {
            std::wstring s(L"TEXTURES:");
            ECResMan::Manager()->AddSource(s, true, 0x186a3, &g_resourceSourceSkipNames, 0, 0, 0);
        }
        {
            std::wstring s(L"PATCH_TEXTURES:");
            ECResMan::Manager()->AddSource(s, true, 0xc351, &g_resourceSourceSkipNames, 0, 1, 0);
        }
        CClientExoApp* app = g_clientExoApp;
        if (app != 0) {
            ModuleResourceManager* mrm = app->moduleResourceManager;
            if (mrm != 0)
                mrm->SwitchTextureQuality(old, level);
        }
        GetAddInManager()->SetTextureQualitySources(level);
    }
}
