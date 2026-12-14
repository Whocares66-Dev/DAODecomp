// 0x004B1C80..0x004B24A0. AddDefaultParameters makes both calls to OnlineFeatures::GetSku.

#include "PCH/OnlinePCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include <limits>
#include "Online/HttpRequest.h"
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "CClientOptions.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"
#include "EngineServices.h"
#include "BuildVersion.h"

// File-scope math constants in .rdata (0x00AEE3CC..0x00AEE3D7).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kHttpRequestZero = 0.0f; // 0x00AEE3D4

extern ECBase::ECString g_emptyString;

extern CClientOptions *g_ClientOptions;

namespace
{
// Each value is constructed before its key, both as temporaries of the call.
inline void SetValue(Online::NameValueMap &map, const ECBase::ECString &key, const ECBase::ECString &value)
{
    map[key] = value;
}

inline bool HasToken(OnlineFeatures *online)
{
    return !online->loginToken.empty();
}

} // namespace

// FUNCTION: 0x004B1C80
ECBase::ECString OnlineFeatures::GetSku()
{
    return gameSku;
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

// FUNCTION: 0x004B1E30
void Online::HttpRequest::AddDefaultParameters()
{
    static const wchar_t *s_addinNameFormat = L"addinName%d";
    static const wchar_t *s_addinVersionFormat = L"addinVersion%d";

    EclipseGame *game = EclipseGame::Get();
    SetValue(headers, L"User-Agent", L"DAO");
    SetValue(headers, L"Accept", L"header");
    SetValue(headers, L"Content-Type", L"application/x-www-form-urlencoded; charset=\"utf-8\"");
    SetValue(headers, L"Cache-Control", L"no-cache");
    SetValue(parameters, L"contentId", L"dragonage_na");
    if (game && !game->GetOnlineFeatures()->GetSku().empty())
        SetValue(parameters, L"SKU", game->GetOnlineFeatures()->GetSku());

    CClientOptions *options = g_ClientOptions;
    if (options)
    {
        SetValue(parameters, L"locale", *options->locale.GetValueAddress());
        SetValue(parameters, L"VOLanguage", *options->voLanguage.GetValueAddress());
    }

    BuildVersion *version = EngineServices::GetBuildVersion();
    if (version)
        SetValue(parameters, L"version", ECBase::ECString(static_cast<long>(version->GetBuildNumber()), 0));

    if (game)
    {
        if (HasToken(game->GetOnlineFeatures()))
            SetValue(parameters, L"token", game->GetOnlineFeatures()->loginToken);
        AddInsManager *records = game->GetAddInManager();
        wchar_t buffer[64];
        for (unsigned i = 0; i < records->GetCount(); ++i)
            if ((*records)[i].isBioWare && (*records)[i].requiresAuthorization)
            {
                wsprintfW(buffer, s_addinNameFormat, i);
                SetValue(parameters, buffer, (*records)[i].uid);
                wsprintfW(buffer, s_addinVersionFormat, i);
                SetValue(parameters, buffer, (*records)[i].version);
            }
    }
}

float DAT_00c2b3f0 = std::numeric_limits<float>::infinity();
double DAT_00c2b3e8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACEB90 `dynamic initializer for 'DAT_00c2b3f0''
// FUNCTION: 0x00ACEBA0 `dynamic initializer for 'DAT_00c2b3e8''
