#include "PRCGUIShared.h"
#include "BuyDownloadMessage.h"
#include "CClientExoApp.h"
#include "ContentManager.h"
#include "DisplayInformationDialogMessage.h"
#include "EclipseGame.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "InstallContentMessage.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "OfferManager.h"
#include "OnlineFeatures.h"
#include "OpenTechnicalHelpMessage.h"
#include "PRCDownloadingContent.h"
#include "PRCOffer.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "RetryDownloadOrInstallMessage.h"
#include "SetAddInSeenMessage.h"
#include "SetOfferSeenMessage.h"
#include "SmartData/TokenManager.h"
#include "UpdateGameMessage.h"

extern CClientExoApp* g_clientExoApp;

void __fastcall OpenWebPage(OnlineFeatures* features, ECBase::ECString url);

namespace GUI {
void __stdcall ShowDialogBoxOk(unsigned int stringId);
}

template<> void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int);
template<> void* ECBase::ECDynArray<PRCOffer*>::At(unsigned int);
template<> void* ECBase::ECDynArray<AddInItem>::At(unsigned int);
template<> ECBase::ECDynArray<PRCOffer*>::ECDynArray(const ECBase::ECDynArray<PRCOffer*>&);
template<> inline ECBase::ECDynArray<PRCOffer*>::~ECDynArray() {}
template<> void std::vector<PRCOffer*>::_Tidy();

static __forceinline void ShowInformationDialog(PRCGUIShared* context, unsigned int stringId)
{
    typedef void (__thiscall *ShowDialog)(PRCGUIShared*, unsigned int);
    reinterpret_cast<ShowDialog>(&GUI::ShowDialogBoxOk)(context, stringId);
}

// FUNCTION: 0x004B2890
DAO_IMPLEMENT_CLASS_INFO(PRCGUIShared, SmartData::SmartObject::StaticClassInfo())

// FUNCTION: 0x004B28F0
PRCGUIShared::~PRCGUIShared()
{
}

// FUNCTION: 0x004B2910
Messages::ClassInfo* PRCGUIShared::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x004B2920
bool __stdcall PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage(const RefreshBalanceAndEntitlementsMessage&)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        if (of->unkDD != 0) {
            of = EclipseGame::Get()->GetOnlineFeatures();
            ContentManager* content = of->contentManager;
            if (content != 0) {
                typedef void (__fastcall *RequestBalance)(ContentManager*);
                reinterpret_cast<RequestBalance>(&OnlineFeatures::RequestWalletBalance)(content);
            }
            of = EclipseGame::Get()->GetOnlineFeatures();
            DADM* d = &of->dadm;
            if (d != 0) {
                d->RequestEntitlementRefresh();
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x004B2980
bool PRCGUIShared::HandleMessage_UpdateGameMessage(const UpdateGameMessage&)
{
    if (g_clientExoApp != 0) {
        IGUISystem* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}

// FUNCTION: 0x004B2A10
bool PRCGUIShared::HandleMessage_InstallContentMessage(const InstallContentMessage& message)
{
    if (g_clientExoApp != 0) {
        IGUISystem* guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0) {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, guiSystem);
            if (message.flag4 != 0) {
                if (EclipseGame::Get() != 0) {
                    EclipseGame* game = EclipseGame::Get();
                    OnlineFeatures* of = game->GetOnlineFeatures();
                    if (&of->dadm != 0) {
                        of->dadm.RestartToInstall();
                    }
                }
            } else {
                flag58 = 0;
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B2AD0
bool PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage(const OpenTechnicalHelpMessage&)
{
    if (g_clientExoApp != 0) {
        if (EclipseGame::Get() != 0) {
            ECBase::ECString url(*LocString(0x6150a).GetText());
            OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
            IGUISystem* guiSystem = g_clientExoApp->guiSystem;
            if (guiSystem != 0) {
                GUI::DialogBoxClosedMessage msg;
                Messages::Send(&msg, guiSystem);
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B3BF0
SmartData::SmartObject* PRCGUIShared::Clone()
{
    return new PRCGUIShared(*this);
}

// FUNCTION: 0x004B3C90
bool PRCGUIShared::HandleMessage_DisplayInformationDialogMessage(const DisplayInformationDialogMessage& message)
{
    ShowInformationDialog(this, message.field4);
    return true;
}

// FUNCTION: 0x004B3E90
bool PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage& message)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            ECBase::ECDynArray<PRCDownloadingContent*>* downloads = cm->field_0xA4.GetValueAddress();
            int count = downloads->InlineSize();
            if (reinterpret_cast<int>(message.unk4) >= 0 && reinterpret_cast<int>(message.unk4) < count) {
                int requestId = (*static_cast<PRCDownloadingContent**>(
                    downloads->At(reinterpret_cast<unsigned int>(message.unk4))))->a0d0.Get();
                int status = (*static_cast<PRCDownloadingContent**>(
                    downloads->At(reinterpret_cast<unsigned int>(message.unk4))))->a108.Get();
                if (requestId != -1) {
                    OnlineFeatures* of2 = EclipseGame::Get()->GetOnlineFeatures();
                    DADM* dadm = &of2->dadm;
                    if (dadm != 0) {
                        switch (status) {
                        case 6:
                        case 13:
                            dadm->RetryInstall(requestId);
                            break;
                        case 1:
                        case 10:
                            dadm->RetryDownload(requestId);
                            break;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x004B3FF0
bool PRCGUIShared::HandleMessage_SetOfferSeenMessage(const SetOfferSeenMessage& message)
{
    if (EclipseGame::Get() != 0) {
        OfferManager* offerManager = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        ContentManager* content = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        ECBase::ECString name(L"");
        if (content != 0) {
            ECBase::ECDynArray<PRCOffer*> offers(*content->field_0xC0.GetValueAddress());
            if (offers.InlineSize() > static_cast<unsigned int>(message.field4)) {
                (*static_cast<PRCOffer**>(offers.At(message.field4)))->a78.Set(true);
                name = *(*static_cast<PRCOffer**>(offers.At(message.field4)))->a0D0.GetValueAddress();
            }
            content->field_0xC0.NotifyObservers();
        }
        if (offerManager != 0 && name.size() != 0) {
            ECBase::ECDynArray<AddInItem>* items = offerManager->GetAddInItems();
            if (items != 0) {
                int count = items->GetCount();
                for (int i = 0; i < count; ++i) {
                    if (static_cast<AddInItem*>(items->At(i))->w38 == name) {
                        static_cast<AddInItem*>(items->At(i))->unk1a4 = 1;
                        break;
                    }
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B4DC0
void PRCGUIShared::RegisterMessageHandlers()
{
    // The registration methods receive the registry in ECX.
    PRCGUIShared* self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_BuyDownloadMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_InstallContentMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_DisplayInformationDialogMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_RetryDownloadOrInstallMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_OpenTechnicalHelpMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_SetOfferSeenMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_SetAddInSeenMessage();
    self = reinterpret_cast<PRCGUIShared*>(MessageRegistry::Get());
    self->RegisterHandler_UpdateGameMessage();
}

static __forceinline void RegisterTokenObject(const ECBase::ECString& name, PRCGUIShared* object)
{
    SmartData::TokenManager::Get()->RegisterToken(name, object);
}

// FUNCTION: 0x004B4E50
PRCGUIShared::PRCGUIShared()
{
    RegisterTokenObject(L"PRCGUIShared", this);
    MessageFactoryRegistry::Get()->RegisterText<RefreshBalanceAndEntitlementsMessage>(L"RefreshBalanceAndEntitlementsMessage");
    MessageFactoryRegistry::Get()->RegisterText<BuyDownloadMessage>(L"BuyDownloadMessage");
    MessageFactoryRegistry::Get()->RegisterText<InstallContentMessage>(L"InstallContentMessage");
    MessageFactoryRegistry::Get()->RegisterText<DisplayInformationDialogMessage>(L"DisplayInformationDialogMessage");
    MessageFactoryRegistry::Get()->RegisterText<RetryDownloadOrInstallMessage>(L"RetryDownloadOrInstallMessage");
    MessageFactoryRegistry::Get()->RegisterText<OpenTechnicalHelpMessage>(L"OpenTechnicalHelpMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetOfferSeenMessage>(L"SetOfferSeenMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetAddInSeenMessage>(L"SetAddInSeenMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateGameMessage>(L"UpdateGameMessage");
    if (StaticClassInfo()->id == -1) {
        this->SmartData::SmartObject::RegisterClass();
        this->PRCGUIShared::RegisterMessageHandlers();
    }
    flag58 = 0;
}
