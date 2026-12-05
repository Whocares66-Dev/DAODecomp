// The original translation unit of the object 0x00733BF0..0x007343E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUICharGenBase.h"
#include "AIMaster.h"
#include "AutoLevelUpMessage.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CharGenAssignAbilityMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenStartMessage.h"
#include "LoadSeededCharactersMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ResetMessage.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "GUI/GUILevelUp.h"
#include "CharGenSelectLevelupClassMessage.h"
#include "SmartData/TokenManager.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "GameModeController.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "SaveGame.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, ResetMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    ResetHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenEndMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    CharGenEndHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAbilityMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    AbilityHandler;

template <> inline ResetHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const ResetMessage &)>(&GUI::GUICharGenBase::HandleMessage));
}

template <> inline CharGenEndHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(
        static_cast<bool (GUI::GUICharGenBase::*)(const CharGenEndMessage &)>(&GUI::GUICharGenBase::HandleMessage));
}

template <> inline AbilityHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const CharGenAssignAbilityMessage &)>(
        &GUI::GUICharGenBase::HandleMessage));
}

namespace GUI
{
// The inherited declaration returns int, but this override leaves EAX
// unspecified.

}

Messages::ClassInfo GUI::GUILevelUp::s_classInfo = {-1, 0};

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenStartMessage,
                                                        &GUI::GUILevelUp::HandleMessage>
    StartHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenSelectLevelupClassMessage,
                                                        &GUI::GUILevelUp::HandleMessage>
    SelectClassHandler;

template <> inline StartHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILevelUp::HandleMessage_CharGenStartMessage);
}

template <> inline SelectClassHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage);
}

static __forceinline void LinkGameMessage(unsigned int &guard, Messages::ClassInfo &info)
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        info.parent = &Messages::GameMessage::s_classInfo;
    }
}

#include "GUI/IPaperdollLister.h"

namespace Online
{
void __cdecl UploadCharacterInfo(bool silent);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    ImportHeroHandler;

template <> inline ImportHeroHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_ImportHeroMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenStartAppearanceHandler;

template <> inline CharGenStartAppearanceHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage);
}

namespace GUI
{
// FUNCTION: 0x00733BF0
void GUICharGenBase::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUICharGenBase::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00733C60
Messages::ClassInfo *GUICharGenBase::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733CB0
GUILevelUp::GUILevelUp(const GUILevelUp &src) : GUICharGenBase(src)
{
}

// FUNCTION: 0x00733D10
bool GUILevelUp::HandleMessage_CharGenStartMessage(const CharGenStartMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x2C;
    event->SetInteger(0, message.isLevelUp);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x00733DD0
bool GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x34;
    event->SetInteger(0, message.classId);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x00733E90
void GUILevelUp::RegisterHandler_CharGenStartMessage()
{
    StartHandler *handler = new StartHandler;
    LinkGameMessage(CharGenStartMessage::GetType::s_guard, CharGenStartMessage::s_classInfo);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenStartMessage::s_classInfo, handler);
}

// FUNCTION: 0x00733F40
void GUILevelUp::RegisterHandler_CharGenSelectLevelupClassMessage()
{
    SelectClassHandler *handler = new SelectClassHandler;
    LinkGameMessage(CharGenSelectLevelupClassMessage::GetType::s_guard, CharGenSelectLevelupClassMessage::s_classInfo);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenSelectLevelupClassMessage::s_classInfo,
                                                        handler);
}

// FUNCTION: 0x00733FF0
SmartData::SmartObject *GUICharGenBase::Clone()
{
    return new GUICharGenBase(*this);
}

void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

// FUNCTION: 0x00734080
SmartData::SmartObject *GUILevelUp::Clone()
{
    return new GUILevelUp(*this);
}

// FUNCTION: 0x007340F0
void GUILevelUp::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUILevelUp *self = reinterpret_cast<GUILevelUp *>(MessageRegistry::Get());
    self->RegisterHandler_CharGenStartMessage();
    self = reinterpret_cast<GUILevelUp *>(MessageRegistry::Get());
    self->RegisterHandler_CharGenSelectLevelupClassMessage();
}

// FUNCTION: 0x00734110
void GUILevelUp::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        GUICharGenBase::RegisterClass();
        GUILevelUp::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00734230
GUILevelUp::GUILevelUp() : GUICharGenBase(L"LevelUp", 8)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILevelUp", this);
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectLevelupClassMessage>(L"CharGenSelectLevelupClassMessage");
}

} // namespace GUI

// From src/GUI/0x00734360_GUI_IPaperdollLister_IPaperdollLister.cpp
// FUNCTION: 0x00734360
inline GUI::IPaperdollLister::~IPaperdollLister()
{
}

#pragma inline_depth(0)
void dao_emit_IPaperdollLister_dtor(GUI::IPaperdollLister *p)
{
    p->GUI::IPaperdollLister::~IPaperdollLister();
}
#pragma inline_depth()

// From
// src/GUI/0x00734390_GUI_GUICharGen_HandleMessage_CharGenUploadInfoMessage.cpp
// FUNCTION: 0x00734390
bool GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage(void *msg)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->UpdateCharacterPortrait();
        Online::UploadCharacterInfo(false);
        return true;
    }
    return false;
}

// From src/GUI/0x007343C0_GUI_GUICharGen_UpdatePaperdoll.cpp
// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->Update(dt);
    }
}
