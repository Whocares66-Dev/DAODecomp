// The original translation unit of the object 0x00722AA0..0x007243C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"
#include "SmartData/TokenManager.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PopupData.h"
#include "PRCInstalledContent.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AddInDetailsMessage.h"
#include "AddInDisableMessage.h"
#include "AddInEnableMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "LocString.h"
#include "ECBase/ECDynArray.h"
#include "GUI/GUILogin.h"
#include "IGUISystem.h"

namespace Messages
{
bool Send(void *message, void *receiver);

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

void __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url);

extern CClientExoApp *g_clientExoApp;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

class PRCInstalledContent;

typedef ECBase::ECDynArray<PRCInstalledContent *> ContentArray;

#include "ListItemLocation.h"
#include <vector>
#include "ListItemIteratorImpl.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "ItemLocation.h"
#include "Gff4/Template.h"
#include "ItemLocationKey.h"
#include "ECBase/ECDynArrayOps.h"

extern unsigned int g_inventoryFlags;

class FlagGuard
{
  public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags = g_inventoryFlags | 0x46;
    }
    ~FlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00722AA0
GUI::GUIContentManager::~GUIContentManager()
{
}

// FUNCTION: 0x00722AC0
void GUI::GUIContentManager::OnShow()
{
    RefreshData();
    GUIScene::OnShow();
}

// FUNCTION: 0x00722AE0
bool ListItemLocation::CanRemove(CCItem *)
{
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723B20;

template <> inline Handler_0x00723B20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInDetailsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723BA0;

template <> inline Handler_0x00723BA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInEnableMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723C20;

template <> inline Handler_0x00723C20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInDisableMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723CA0;

template <> inline Handler_0x00723CA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInStatusMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723D20;

template <> inline Handler_0x00723D20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723DA0;

template <> inline Handler_0x00723DA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage);
}

#pragma warning(disable : 4716)

// From
// src/GUI/0x00722AF0_GUI_GUIContentManager_HandleMessage_AddInStatusMessage.cpp
// FUNCTION: 0x00722AF0
bool GUI::GUIContentManager::HandleMessage_AddInStatusMessage(const AddInStatusMessage &message)
{
    EclipseGame::Get()->GetAddInManager()->IsEnabled((ECBase::ECString *)&message.name);
    return true;
}

// the exe folds this trivial body with Stub::ReturnTrue_4 (0x00722AE0)
bool GUI::GUIContentManager::HandleMessage_AddInDetailsMessage(AddInDetailsMessage const &)
{
    return 1;
}

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUI::GUIContentManager::Close()
{
    GUIScene::Close();
}

Messages::ClassInfo GUI::GUIContentManager::s_classInfo = {-1, 0};

static __forceinline MessageRegistry *AsRegistry(GUI::GUIContentManager *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

// FUNCTION: 0x00723540
Messages::ClassInfo *GUI::GUIContentManager::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00723590
void GUI::GUIContentManager::RefreshData()
{
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *game = EclipseGame::Get();
        OnlineFeatures *online = game->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            cm->Refresh(1, 1);
        }
    }
}

// FUNCTION: 0x007235C0
bool GUI::GUIContentManager::HandleMessage_AddInEnableMessage(const ::AddInEnableMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            unsigned int id = ((GUIContentManager *)cm)->ContentIdAt(message.contentIndex);
            if (id != 0)
            {
                PRCInstalledContent *content = reinterpret_cast<PRCInstalledContent *>(id);
                if (EclipseGame::Get() != 0)
                {
                    if (EclipseGame::Get()->GetAddInManager()->HasPrerequisites(*content->aD0.GetValueAddress()))
                    {
                        PopupData popup;
                        ECBase::ECString command(L"PRCContentManager.GUIPRCDialogResult 1 ");
                        command.append((unsigned long)message.contentIndex);
                        popup.first.SetStringId(0x590bc);
                        *(unsigned char *)&popup.showInputBox = 0;
                        popup.locs28[0].SetStringId(0x4f76c);
                        popup.slots[0].Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.locs28[1].SetStringId(0x590bd);
                        popup.slots[1] = command;
                        GUI::DragonAgeGUISystem *gui =
                            static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                        if (gui != 0)
                        {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                EclipseGame::Get()->GetAddInManager()->EnableAddIn(*content->microContentId.GetValueAddress(), true,
                                                                   false);
                EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
                RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}

// FUNCTION: 0x007237C0
bool GUI::GUIContentManager::HandleMessage_AddInDisableMessage(const ::AddInDisableMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            unsigned int id = ((GUIContentManager *)cm)->ContentIdAt(message.contentIndex);
            if (id != 0)
            {
                PRCInstalledContent *content = reinterpret_cast<PRCInstalledContent *>(id);
                if (EclipseGame::Get() != 0)
                {
                    if (EclipseGame::Get()->GetAddInManager()->HasPrerequisites(*content->aD0.GetValueAddress()))
                    {
                        PopupData popup;
                        ECBase::ECString command(L"PRCContentManager.GUIPRCDialogResult 2 ");
                        command.append((unsigned long)message.contentIndex);
                        popup.first.SetStringId(0x590be);
                        *(unsigned char *)&popup.showInputBox = 0;
                        popup.locs28[0].SetStringId(0x4f76c);
                        popup.slots[0].Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.locs28[1].SetStringId(0x590bd);
                        popup.slots[1] = command;
                        GUI::DragonAgeGUISystem *gui =
                            static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                        if (gui != 0)
                        {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                EclipseGame::Get()->GetAddInManager()->Disable(*content->microContentId.GetValueAddress(), true, false);
                EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
                RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}

// FUNCTION: 0x007239C0
bool GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage(const ::GUIPRCDialogResultMessage &message)
{
    void *sys = g_clientExoApp->guiSystem;
    if (sys != 0)
    {
        GUI::DialogBoxClosedMessage closed;
        Messages::Send(&closed, static_cast<Messages::MessageReceiver *>(sys));
    }
    unsigned int id = 0;
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        if (online->contentManager != 0)
        {
            id = ((GUIContentManager *)online->contentManager)->ContentIdAt(message.contentIndex);
        }
    }
    int choice = message.dialogChoice;
    if (choice > 0 && id != 0)
    {
        PRCInstalledContent *content = reinterpret_cast<PRCInstalledContent *>(id);
        choice = choice - 1;
        if (choice != 0)
        {
            choice = choice - 1;
            if (choice == 0)
            {
                EclipseGame::Get()->GetAddInManager()->Disable(*content->aD0.GetValueAddress(), 1,
                                                               (unsigned char)choice);
            }
        }
        else
        {
            EclipseGame::Get()->GetAddInManager()->EnableAddIn(*content->aD0.GetValueAddress(), 1, 0);
        }
        EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
        RefreshData();
    }
    return true;
}

// FUNCTION: 0x00723AF0
bool GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage(const ::GoToRedeemCodeMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        GUIContentManager *cm = (GUIContentManager *)online->contentManager;
        if (cm != 0)
        {
            cm->OpenRedeemCodePage();
        }
    }
    return true;
}

// FUNCTION: 0x00723B20
void GUI::GUIContentManager::RegisterHandler_AddInDetailsMessage()
{
    Handler_0x00723B20 *h = new Handler_0x00723B20;
    if ((AddInDetailsMessage::GetType::s_guard & 1) == 0)
    {
        AddInDetailsMessage::GetType::s_guard |= 1;
        AddInDetailsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &AddInDetailsMessage::s_classInfo, h);
}

// FUNCTION: 0x00723BA0
void GUI::GUIContentManager::RegisterHandler_AddInEnableMessage()
{
    Handler_0x00723BA0 *h = new Handler_0x00723BA0;
    if ((AddInEnableMessage::GetType::s_guard & 1) == 0)
    {
        AddInEnableMessage::GetType::s_guard |= 1;
        AddInEnableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &AddInEnableMessage::s_classInfo, h);
}

// FUNCTION: 0x00723C20
void GUI::GUIContentManager::RegisterHandler_AddInDisableMessage()
{
    Handler_0x00723C20 *h = new Handler_0x00723C20;
    if ((AddInDisableMessage::GetType::s_guard & 1) == 0)
    {
        AddInDisableMessage::GetType::s_guard |= 1;
        AddInDisableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &AddInDisableMessage::s_classInfo, h);
}

// FUNCTION: 0x00723CA0
void GUI::GUIContentManager::RegisterHandler_AddInStatusMessage()
{
    Handler_0x00723CA0 *h = new Handler_0x00723CA0;
    if ((AddInStatusMessage::GetType::s_guard & 1) == 0)
    {
        AddInStatusMessage::GetType::s_guard |= 1;
        AddInStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &AddInStatusMessage::s_classInfo, h);
}

// FUNCTION: 0x00723D20
void GUI::GUIContentManager::RegisterHandler_GoToRedeemCodeMessage()
{
    Handler_0x00723D20 *h = new Handler_0x00723D20;
    if ((GoToRedeemCodeMessage::GetType::s_guard & 1) == 0)
    {
        GoToRedeemCodeMessage::GetType::s_guard |= 1;
        GoToRedeemCodeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &GoToRedeemCodeMessage::s_classInfo, h);
}

// FUNCTION: 0x00723DA0
void GUI::GUIContentManager::RegisterHandler_GUIPRCDialogResultMessage()
{
    Handler_0x00723DA0 *h = new Handler_0x00723DA0;
    if ((GUIPRCDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIPRCDialogResultMessage::GetType::s_guard |= 1;
        GUIPRCDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &GUIPRCDialogResultMessage::s_classInfo, h);
}

// FUNCTION: 0x00723E20
SmartData::SmartObject *GUI::GUIContentManager::Clone()
{
    return new GUIContentManager(*this);
}

// FUNCTION: 0x00723EA0
void GUI::GUIContentManager::RegisterMessageHandlers()
{
    GUIContentManager *self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInDetailsMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInEnableMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInDisableMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInStatusMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_GoToRedeemCodeMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_GUIPRCDialogResultMessage();
}

// FUNCTION: 0x00723EF0
void GUI::GUIContentManager::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIContentManager::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007243C0
GUI::GUIContentManager::GUIContentManager() : GUIScene(L"PRCContentManager", L"PRCContentManager", 5, 0, 0x20)
{
    SmartData::TokenManager::Get()->RegisterToken(L"PRCContentManager", this);
    MessageFactoryRegistry::Get()->RegisterText<AddInEnableMessage>(L"AddInEnableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDisableMessage>(L"AddInDisableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDetailsMessage>(L"AddInDetailsMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInStatusMessage>(L"AddInStatusMessage");
    MessageFactoryRegistry::Get()->RegisterText<GoToRedeemCodeMessage>(L"GoToRedeemCodeMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUIPRCDialogResultMessage>(L"GUIPRCDialogResultMessage");
}
