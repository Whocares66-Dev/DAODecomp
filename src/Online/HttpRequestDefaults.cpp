#include <windows.h>
#include "Online/HttpRequest.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "CClientOptions.h"
#include "EngineServices.h"
#include "BuildVersion.h"

extern CClientOptions *g_ClientOptions;

namespace
{
// Each value is constructed before its key, both as temporaries of the call.
__forceinline void SetValue(Online::NameValueMap &map, const ECBase::ECString &key, const ECBase::ECString &value)
{
    map[key] = value;
}
__forceinline bool HasToken(OnlineFeatures *online)
{
    return !online->str6BE8.empty();
}
} // namespace

// FUNCTION: 0x004B1E30
void Online::HttpRequest::AddDefaultParameters()
{
    static const wchar_t *s_addinNameFormat = L"addinName%d";
    static const wchar_t *s_addinVersionFormat = L"addinVersion%d";

    EclipseGame *game = EclipseGame::Get();
    NameValueMap *params = 0;
    SetValue(headers, L"User-Agent", L"DAO");
    SetValue(headers, L"Accept", L"header");
    SetValue(headers, L"Content-Type", L"application/x-www-form-urlencoded; charset=\"utf-8\"");
    SetValue(headers, L"Cache-Control", L"no-cache");
    SetValue(*(params = &parameters), L"contentId", L"dragonage_na");
    if (game && !game->GetOnlineFeatures()->GetSku().empty())
        SetValue(*params, L"SKU", game->GetOnlineFeatures()->GetSku());

    CClientOptions *options = g_ClientOptions;
    if (options)
    {
        SetValue(*params, L"locale", *options->attr118.GetValueAddress());
        SetValue(*params, L"VOLanguage", *options->attr140.GetValueAddress());
    }

    BuildVersion *version = reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion());
    if (version)
        SetValue(*params, L"version", ECBase::ECString((long)version->GetBuildNumber(), (const wchar_t *)0));

    if (game)
    {
        if (HasToken(game->GetOnlineFeatures()))
            SetValue(*params, L"token", game->GetOnlineFeatures()->str6BE8);
        AddInsManager *records = game->GetAddInManager();
        wchar_t buffer[64];
        for (unsigned i = 0; i < records->GetCount(); ++i)
            if ((*records)[i].b15c && (*records)[i].b15e)
            {
                wsprintfW(buffer, s_addinNameFormat, i);
                SetValue(*params, buffer, (*records)[i].w1c);
                wsprintfW(buffer, s_addinVersionFormat, i);
                SetValue(*params, buffer, (*records)[i].wfc);
            }
    }
}
