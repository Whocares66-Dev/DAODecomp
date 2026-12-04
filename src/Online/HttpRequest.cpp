#include "Online/HttpRequest.h"
#include "XMLParser2/XMLAttributes.h"
#include <windows.h>
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "AddInRecord.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "ContentManager.h"
#include "DADM.h"
#include "EclipseGame.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "HttpManager.h"
#include "LockerManager.h"
#include "ModuleResourceManager.h"
#include "OfferManager.h"
#include "LocString.h"
#include "ECBase/ECDynArrayOps.h"

extern ECBase::ECString g_emptyString;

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
extern CClientExoApp *g_clientExoApp;
extern CClientOptions *g_ClientOptions;

// Out of line in the exe for these elements (0x005B74E0, 0x00478240,
// 0x004782A0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
