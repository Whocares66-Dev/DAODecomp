// The original translation unit of the object 0x00733930..0x00734360 (tools/tu_map.py), functions in exe order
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
#include "ECBase/ECString.h"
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
#include "Messages/DataStream.h"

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

Messages::ClassInfo CharGenSelectLevelupClassMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectLevelupClassMessage::GetType::s_guard;

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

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

// The implicit destructor (a jump to GUIScene's); the linker folds the other scene classes' copies into this one.
// FUNCTION: 0x00733930 GUI::GUICharGenBase::~GUICharGenBase

namespace GUI
{
// FUNCTION: 0x00733940
GUILevelUp::~GUILevelUp()
{
}

} // namespace GUI

// From src/Messaging/0x00733990_CharGenSelectLevelupClassMessage_GetType.cpp
// FUNCTION: 0x00733990
void *CharGenSelectLevelupClassMessage::GetType()
{
    if ((CharGenSelectLevelupClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectLevelupClassMessage::GetType::s_guard = CharGenSelectLevelupClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007339D0_CharGenSelectLevelupClassMessage_InitType.cpp
// FUNCTION: 0x007339D0
void CharGenSelectLevelupClassMessage::InitType()
{
    if ((CharGenSelectLevelupClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectLevelupClassMessage::GetType::s_guard = CharGenSelectLevelupClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00733A30_CharGenSelectLevelupClassMessage_GetName.cpp
// FUNCTION: 0x00733A30
void *CharGenSelectLevelupClassMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectLevelupClassMessage");
    return (void *)&s_name;
}

namespace GUI
{
// FUNCTION: 0x00733AA0
Messages::ClassInfo *GUILevelUp::GetClassInfo()
{
    return StaticClassInfo();
}

} // namespace GUI

// From src/Messaging/0x00733B00_CharGenSelectLevelupClassMessage_Create.cpp
// FUNCTION: 0x00733B00
void *CharGenSelectLevelupClassMessage::Create()
{
    CharGenSelectLevelupClassMessage *p = new CharGenSelectLevelupClassMessage();
    return p;
}

// From src/Messaging/0x00733B80_CharGenSelectLevelupClassMessage_Clone.cpp
// FUNCTION: 0x00733B80
void *CharGenSelectLevelupClassMessage::Clone()
{
    return new CharGenSelectLevelupClassMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectLevelupClassMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectLevelupClassMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectLevelupClassMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectLevelupClassMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void CharGenSelectLevelupClassMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&classId);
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

#pragma inline_depth(0)
void dao_emit_IPaperdollLister_dtor(GUI::IPaperdollLister *p)
{
    p->GUI::IPaperdollLister::~IPaperdollLister();
}
#pragma inline_depth()
