// The original translation unit of the object 0x004B1CB0..0x004B24A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#include <limits>

// File-scope math constants in .rdata (0x00AEE3CC..0x00AEE3D7).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kHttpRequestEpsilon = 0.000001f; // 0x00AEE3CC
extern const float kHttpRequestPi = 3.1415927f;     // 0x00AEE3D0
extern const float kHttpRequestZero = 0.0f;         // 0x00AEE3D4

#define DAO_FORCEINLINE_NAMEVALUEMAP_DTOR
#include "Online/HttpRequest.h"
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "CClientOptions.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"

extern ECBase::ECString g_emptyString;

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

// FUNCTION: 0x004B1C80
ECBase::ECString OnlineFeatures::GetSku()
{
    return str6C74;
}

// FUNCTION: 0x004B1CB0
void Online::HttpRequest::BuildHeaders(ECBase::ECString &out)
{
    out = g_emptyString;
    for (NameValueMap::Cursor it = headers.First(); it.second; headers.Next(it))
    {
        out.append(headers.GetKey(it));
        out.append(L": ");
        out.append(headers.GetValue(it));
        out.append(L"\r\n");
    }
}

// From src/Online/0x004B1D60_Online_HttpRequest_BuildQueryString.cpp
// FUNCTION: 0x004B1D60
void Online::HttpRequest::BuildQueryString(ECBase::ECString &out)
{
    if (enabled == 0 && parameters.size() > 0)
    {
        out.Assign(L"?");
    }
    else
    {
        out.Assign(L"");
    }
    bool first = false;
    for (NameValueMap::Cursor it = parameters.First(); it.second; parameters.Next(it))
    {
        if (first)
        {
            out.append(1, L'&');
        }
        out.append(parameters.GetKey(it));
        out.append(1, L'=');
        out.append(parameters.GetValue(it));
        first = true;
    }
}

// From src/Online/0x004896D0_OnlineFeatures_Update.cpp

void FUN_0042EBD0();

// Out of line in the exe for these elements (0x005B74E0, 0x00478240,
// 0x004782A0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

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

float DAT_00c2b3f0 = std::numeric_limits<float>::infinity();
double DAT_00c2b3e8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACEB90 `dynamic initializer for 'DAT_00c2b3f0''
// FUNCTION: 0x00ACEBA0 `dynamic initializer for 'DAT_00c2b3e8''
