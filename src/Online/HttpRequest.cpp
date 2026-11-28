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
#include "HttpManager.h"
#include "EclipseGame.h"
#define LOCSTRING_GETTEXT_REF
#include <LocString.h>
void FUN_0042EBD0();
extern "C" void _invalid_parameter_noinfo();
namespace ECBase
{
struct Achievement
{
    char pad[0x48];
    ECBase::ECString name;
    char pad2[0xf0 - 0x64];
    ECBase::ECString desc;
};
struct AddInRecord
{
    char pad[0x15e];
    bool unk15E;
    char pad2[0xd];
    bool unk16C;
};
// Out of line in the exe for these elements (0x005B74E0, 0x00478240,
// 0x004782A0).
template <> void *ECDynArray<int>::At(unsigned int n);
template <> void *ECDynArray<Achievement>::At(unsigned int n);
template <> void *ECDynArray<AddInRecord>::At(unsigned int n);
} // namespace ECBase
namespace Core
{
template <class T> class VectorOps
{
  public:
    void VectorClear(bool);
};
} // namespace Core
class ContentManager
{
  public:
    void ClearDirtyFlags();
    void ShowPendingPopup();
};
class LockerManager
{
  public:
    void Update();
};
class OfferManager
{
  public:
    void Update();
};
class DADM
{
  public:
    char pad[0x1c];
    int state;
    void Update();
};
class Stub
{
  public:
    int unk0, unk4, unk8;
    float unkC;
    __declspec(noinline) float GetFloat_0xC();
};
// The getter at 0x00478290 (body also in CCArea.cpp). inline: VC8 compiles it
// after Update, so Update assumes eax/ecx/edx clobbered and keeps the GUI and
// its vtable in edi/ebx.
inline float Stub::GetFloat_0xC()
{
    return unkC;
}
class CClientOptions
{
  public:
    char pad[0x190];
    Stub unk190;
};
extern CClientOptions *g_ClientOptions;
namespace GUI
{
class DragonAgeGUISystem
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual bool ShowAchievementUnlocked(const ECBase::ECString &, const ECBase::ECString &, const ECBase::ECString &,
                                         float);
    void ShowAndPushScene(unsigned int);
};
} // namespace GUI
class GameModeController
{
  public:
    char pad[0x78];
    int currentMode;
};
class ModuleResourceManager
{
  public:
    void UnloadModuleResources();
};
class CClientExoApp
{
  public:
    char pad[0xc0];
    ModuleResourceManager *moduleResourceManager;
    char pad2[0x114 - 0xc4];
    GameModeController *gameModeController;
    char pad3[0x158 - 0x118];
    GUI::DragonAgeGUISystem *guiSystem;
    void SendResumeGame();
};
extern CClientExoApp *g_clientExoApp;
class AddInsManager : public ECBase::ECDynArray<ECBase::AddInRecord>
{
  public:
    void ApplyChanges();
};

class OnlineFeatures
{
  public:
    char pad0[0x61];
    bool unk61;
    char pad62[0xdc - 0x62];
    bool unkDC;
    char padDD;
    bool unkDE;
    char padDF[5];
    unsigned char unkE4;
    char padE5[8];
    bool unkED;
    char padEE[0x11c - 0xee];
    ECBase::ECDynArray<int> unk11C;
    char pad12c[0x6b80 - 0x12c];
    ECBase::ECDynArray<int> unk6B80;
    char pad6b90[0x6c90 - 0x6b90];
    Core::VectorOps<unsigned int> unk6C90;
    char pad6c91[0x6d18 - 0x6c91];
    LockerManager *lockerManager;
    OfferManager *offerMgr;
    ContentManager *contentManager;
    ContentManager *contentManager2;
    HttpManager *httpManager;
    DADM dadm;
    char pad6d4c[0x6ef0 - 0x6d4c];
    ECBase::ECDynArray<ECBase::Achievement> achievements;
    void Update();
    void ProcessHttpResponses();
    void BeginConnect();
    void SetPrcRebootFlag(unsigned char);
    bool CanShowOnlineScreen(int);
};
// FUNCTION: 0x004896D0
void OnlineFeatures::Update()
{
    FUN_0042EBD0();
    if (contentManager)
        contentManager->ClearDirtyFlags();
    if (unkDE && lockerManager)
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
    if (unk11C.size() && CanShowOnlineScreen(static_cast<const ECBase::ECDynArray<int> &>(unk11C)[0]) && g_clientExoApp)
    {
        GUI::DragonAgeGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui)
        {
            gui->ShowAndPushScene(*(int *)unk11C.At(0));
            ((ECBase::ECDynArray<unsigned int> *)&unk11C)->RemoveAt(0);
        }
    }
    if (unk6B80.size() && CanShowOnlineScreen(0x37) && g_clientExoApp && g_clientExoApp->guiSystem &&
        *(int *)unk6B80.At(0) >= 0 && *(int *)unk6B80.At(0) < (int)achievements.GetCount())
    {
        ECBase::ECString title(LocString(0x5b89b).GetText());
        ECBase::ECString name(((ECBase::Achievement *)achievements.At(*(int *)unk6B80.At(0)))->name);
        ECBase::ECString desc(((ECBase::Achievement *)achievements.At(*(int *)unk6B80.At(0)))->desc);
        if (g_clientExoApp->guiSystem->ShowAchievementUnlocked(title, name, desc,
                                                               g_ClientOptions->unk190.GetFloat_0xC()))
            ((ECBase::ECDynArray<unsigned int> *)&unk6B80)->RemoveAt(0);
    }
    if (!unkDC && unkE4 == 1)
        BeginConnect();
    if (g_clientExoApp)
    {
        GameModeController *mode = g_clientExoApp->gameModeController;
        if (mode && unk61 && mode->currentMode == 8 && EclipseGame::Get())
        {
            AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
            for (unsigned int i = 0; i < mgr->GetCount(); ++i)
                if (((ECBase::AddInRecord *)mgr->At(i))->unk15E)
                    ((ECBase::AddInRecord *)mgr->At(i))->unk16C = true;
            unk6C90.VectorClear(false);
            ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
            if (resources)
                resources->UnloadModuleResources();
            EclipseGame::Get()->GetAddInManager()->ApplyChanges();
            unk61 = false;
            if (unkED)
            {
                SetPrcRebootFlag(0);
                g_clientExoApp->SendResumeGame();
            }
        }
    }
}
