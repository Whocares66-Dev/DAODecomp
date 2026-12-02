#include "Online/HttpRequest.h"
#include "XMLParser2/XMLAttributes.h"

extern ECBase::ECString g_emptyString;

namespace Online
{
class XMLAttributesPair
{
  public:
    int pad0[2];
    XMLParser2::XMLAttributes first;
    XMLParser2::XMLAttributes second;
    ~XMLAttributesPair();
};
} // namespace Online

// FUNCTION: 0x00484AE0
Online::XMLAttributesPair::~XMLAttributesPair()
{
}

// From src/Online/0x004B1CB0_Online_HttpRequest_BuildHeaders.cpp
// FUNCTION: 0x00489640
Online::HttpRequest::HttpRequest(unsigned type, bool withDefaults)
    : enabled(1), type(type), parameters(ECBase::ECString()), headers(ECBase::ECString())
{
    if (withDefaults)
        AddDefaultParameters();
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

void FUN_0042EBD0();
extern CClientExoApp *g_clientExoApp;
extern CClientOptions *g_ClientOptions;

// Out of line in the exe for these elements (0x005B74E0, 0x00478240,
// 0x004782A0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);
template <> void *ECBase::ECDynArray<OnlineFeatures::Achievement>::At(unsigned int n);
template <> void *ECBase::ECDynArray<AddInRecord>::At(unsigned int n);
template <> float SmartData::Attribute<float>::Get() throw();

// FUNCTION: 0x004896D0
void OnlineFeatures::Update()
{
    FUN_0042EBD0();
    if (contentManager)
        contentManager->ClearDirtyFlags();
    if (storeAvailable && lockerManager)
        lockerManager->Update();
    if (offerMgr)
        offerMgr->Update();
    if (contentManager)
        contentManager->ShowPendingPopup();
    DADM *d = &dadm;
    if (d->state != 0 && d->state != 1)
        d->Update();
    if (httpManager)
    {
        httpManager->Update();
        if ((int)httpManager->records.size() > 0)
            ProcessHttpResponses();
    }
    if (vec11C.size() && CanShowOnlineScreen(static_cast<const ECBase::ECDynArray<int> &>(vec11C)[0]) && g_clientExoApp)
    {
        GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (gui)
        {
            gui->ShowAndPushScene(*(int *)vec11C.At(0));
            ((ECBase::ECDynArray<unsigned int> *)&vec11C)->RemoveAt(0);
        }
    }
    if (vec6B80.size() && CanShowOnlineScreen(0x37) && g_clientExoApp && g_clientExoApp->guiSystem &&
        *(int *)vec6B80.At(0) >= 0 && *(int *)vec6B80.At(0) < (int)vec6EF0.GetCount())
    {
        ECBase::ECString title(*LocString(0x5b89b).GetText());
        ECBase::ECString name(((Achievement *)vec6EF0.At(*(int *)vec6B80.At(0)))->str48);
        ECBase::ECString desc(((Achievement *)vec6EF0.At(*(int *)vec6B80.At(0)))->strF0);
        if (g_clientExoApp->guiSystem->ShowAchievementUnlocked(&title, &name, &desc, g_ClientOptions->attr190.Get()))
            ((ECBase::ECDynArray<unsigned int> *)&vec6B80)->RemoveAt(0);
    }
    if (!isConnected && connectPending == 1)
        BeginConnect();
    if (g_clientExoApp)
    {
        GameModeController *mode = g_clientExoApp->gameModeController;
        if (mode && unk61 && mode->currentMode == 8 && EclipseGame::Get())
        {
            AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
            for (unsigned int i = 0; i < mgr->GetCount(); ++i)
                if (((AddInRecord *)mgr->At(i))->b15e)
                    ((AddInRecord *)mgr->At(i))->b16c = true;
            vec6C90.Clear(false);
            ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
            if (resources)
                resources->UnloadModuleResources();
            EclipseGame::Get()->GetAddInManager()->ApplyChanges();
            unk61 = false;
            if (prcRebootFlag)
            {
                SetPrcRebootFlag(0);
                g_clientExoApp->SendResumeGame();
            }
        }
    }
}

// The getter (0x00478290, one folded body) is out of line; defined after Update,
// so Update calls it with the standard convention but knows it only reads.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() throw()
{
    return value;
}
