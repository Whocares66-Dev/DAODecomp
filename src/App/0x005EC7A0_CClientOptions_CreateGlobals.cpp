#include "CClientOptions.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"

extern CClientOptions* g_ClientOptions;
extern CClientOptions* g_ClientOptionsSaved;
extern CClientOptions* g_ClientOptionsDefaults;

namespace {
// the comparison's temporary, its address taken after the call's own (the derived constructor inlined, so the call
// uses the temporary's address rather than the base constructor's return value)
struct NarrowTemp : ECBase::ECString {
    __forceinline NarrowTemp(const char* s) : ECBase::ECString(s) {}
};
}

// FUNCTION: 0x005EC7A0
void __cdecl CClientOptions::CreateGlobals(void)
{
    g_ClientOptions = new CClientOptions();
    SmartData::TokenManager::Get()->RegisterToken(L"ClientOptions", g_ClientOptions);
    SmartData::TokenManager::Get()->RegisterToken(L"DebugOptions", &g_ClientOptions->debugOptions);
    g_ClientOptionsSaved = new CClientOptions();
    g_ClientOptionsDefaults = new CClientOptions();
    g_ClientOptions->LoadFromDragonAgeIni();
    if (EclipseGame::Get()->GetVOLanguageOverride() != &NarrowTemp("")) {
        g_ClientOptions->attr140.Set(EclipseGame::Get()->GetVOLanguageOverride());
    }
    if (EclipseGame::Get()->GetLocaleOverride() != &NarrowTemp("")) {
        g_ClientOptions->attr118.Set(EclipseGame::Get()->GetLocaleOverride());
    }
    g_ClientOptions->CopyToSaved(false);
}
