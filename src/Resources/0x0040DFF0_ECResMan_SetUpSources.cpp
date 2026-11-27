#include <vector>
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "EclipseGame.h"
#include "CClientOptions.h"

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;
extern CClientOptions* g_ClientOptions;

namespace ECResMan {
bool __fastcall SetUpSources(EclipseGame* game);
}

// AddSource takes the name by address; callers hand it a string value.
static __forceinline void AddNamedSource(const ECBase::ECString& name, unsigned flag, int priority, void* skip, int p6)
{
    ECResMan::Manager()->AddSource(const_cast<ECBase::ECString*>(&name), flag, (void*)priority, skip, 0, (void*)p6, 0);
}

// FUNCTION: 0x0040DFF0
bool __fastcall ECResMan::SetUpSources(EclipseGame* game)
{
    g_resourceSourceSkipNames.push_back(L"toolset");
    g_resourceSourceSkipNames.push_back(L"resmetrics");
    ECResMan::Manager()->RegisterSourceMaker(0, (void*)DirectorySource::CreateLoose);
    ECResMan::Manager()->RegisterSourceMaker(3, (void*)ErfSource::Create);
    ECResMan::Manager()->RegisterSourceMaker(1, (void*)DirectorySource::CreateTree);
    ECResMan::Manager()->RegisterSourceMaker(2, (void*)RIMSource::Create);
    void* skip = &g_resourceSourceSkipNames;
    AddNamedSource(L"AUDIO_SOUND:", 1, 0x186a8, skip, 0);
    AddNamedSource(L"AUDIO_VO:", 1, 0x186a6, skip, 0);
    AddNamedSource(L"DATA:", 1, 0x186a5, skip, 0);
    AddNamedSource(L"WRITE_DATA:", 1, 0x4e27, skip, 1);
    AddNamedSource(L"ENV:", 0, 0x186a2, 0, 0);
    if (g_ClientOptions)
        game->SetTextureQuality(g_ClientOptions->texturePack.Get());
    else
        game->SetTextureQuality(1);
    AddNamedSource(L"PATCH:", 1, 100000, skip, 1);
    AddNamedSource(L"WRITE_PATCH:", 1, 0x4e25, skip, 1);
    AddNamedSource(L"OVERRIDE:", 1, 1, 0, 1);
    AddNamedSource(L"WRITE_OVERRIDE:", 1, 0, 0, 1);
    ECBase::ECString loc(*g_ClientOptions->attr118.GetValueAddress());
    AddNamedSource(ECBase::operator+(L"LOCALE:", loc) + L"\\", 1, 0x186a1, 0, 0);
    AddNamedSource(ECBase::operator+(L"WRITE_LOCALE:", loc) + L"\\", 1, 0x4e26, 0, 0);
    return true;
}
