#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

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

// Word-aligned storage keeps VC8 from adding a second /GS cookie for the
// string's SSO array. The object itself is a real allocator-aware ECString.
class TextureStringStorage {
public:
    __forceinline TextureStringStorage(const wchar_t* text) {
        get().ECBase::ECString::ECString(text);
    }
    __forceinline ~TextureStringStorage() { get().~ECString(); }
    __forceinline ECBase::ECString& get() {
        return *reinterpret_cast<ECBase::ECString*>(words);
    }
    __forceinline operator ECBase::ECString&() { return get(); }
private:
    unsigned words[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

// Member-call view for the LTCG concatenation entry points.
class StringConcat {
public:
    TextureStringStorage FUN_004C3420(const wchar_t*) const;
    TextureStringStorage FUN_004C3360(const ECBase::ECString&) const;
};

namespace ECResMan {
class ResMan {
public:
    bool ReleaseSource(ECBase::ECString& name);
    void AddSource(ECBase::ECString& name, bool flag, int size, void* skip, int p, int u10, int u12);
};
ResMan* Manager();
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    bool Add(ECBase::ECString& name, ECBase::ECString& path);
    bool Remove(ECBase::ECString& name);
};
}

class EclipseGame {
public:
    int level;                    // +0x00
    ECBase::ECString textureQualityName; // +0x04
    ECBase::ECString str20;           // +0x20
    AddInsManager* GetAddInManager();
    void SetTextureQuality(int level);
};

// FUNCTION: 0x00402E30
void EclipseGame::SetTextureQuality(int level)
{
    int old = this->level;
    if (old != level) {
        if (!textureQualityName.empty()) {
            {
                TextureStringStorage s(L"PATCH_TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                TextureStringStorage s(L"TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                TextureStringStorage s(L"PATCH_TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
            {
                TextureStringStorage s(L"TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
        }
        this->level = level;
        switch (level) {
        case 2:
            textureQualityName.Assign(L"high");
            break;
        default:
            textureQualityName.Assign(L"medium");
            break;
        }
        {
            TextureStringStorage s(L"PATCH_TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s, ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20).FUN_004C3420(L"packages\\core\\textures\\patch_")).FUN_004C3360(textureQualityName)).FUN_004C3420(L"\\"));
        }
        {
            TextureStringStorage s(L"TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s, ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20).FUN_004C3420(L"packages\\core\\textures\\")).FUN_004C3360(textureQualityName)).FUN_004C3420(L"\\"));
        }
        {
            TextureStringStorage s(L"TEXTURES:");
            ECResMan::Manager()->AddSource(s, true, 0x186a3, &g_resourceSourceSkipNames, 0, 0, 0);
        }
        {
            TextureStringStorage s(L"PATCH_TEXTURES:");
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
