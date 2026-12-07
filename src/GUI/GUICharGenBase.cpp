#include "PCH/GUIPCH.h"
#include "Math/MathEpsilon.h"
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
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Private/MessageHandler.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/MessageReceiver.h"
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
#include "SmartData/TokenManager.h"
#include "Messages/DataStream.h"
#include "PerformAbilityMessage.h"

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

template <class MessageType, class Guard> static __forceinline void LinkGameMessageClass(Guard &guard)
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MessageType::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

namespace GUI
{
// The inherited declaration returns int, but this override leaves EAX
// unspecified.
#pragma warning(push)
#pragma warning(disable : 4716)

} // namespace GUI

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    Handler;

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

}

static __forceinline void SendTelemetry()
{
    ECBase::ECString zero("0");
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4c415554, &zero, 0);
}

static __forceinline void ClearCreature(const ECBase::ECString &name)
{
    SmartData::TokenManager *tokens = SmartData::TokenManager::Get();
    tokens->ClearObject(tokens->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

Messages::ClassInfo GUI::GUICharGenBase::s_classInfo = {-1, 0};

Messages::ClassInfo LoadSeededCharactersMessage::s_classInfo = {-1, 0};

unsigned int LoadSeededCharactersMessage::GetType::s_guard;

// From src/Messaging/0x007FBC10_LoadSeededCharactersMessage_Create.cpp
// FUNCTION: 0x007FBC10
void *LoadSeededCharactersMessage::Create()
{
    return new LoadSeededCharactersMessage();
}

// From
// src/Messaging/0x007FBC70_UpdatePaperDollFromSeededCharacterMessage_Create.cpp
// FUNCTION: 0x007FBC70
void *UpdatePaperDollFromSeededCharacterMessage::Create()
{
    return new UpdatePaperDollFromSeededCharacterMessage();
}

// From src/Messaging/0x007FBCF0_LoadSeededCharactersMessage_GetType.cpp
// FUNCTION: 0x007FBCF0
void *LoadSeededCharactersMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBD20_LoadSeededCharactersMessage_Clone.cpp
// FUNCTION: 0x007FBD20
void *LoadSeededCharactersMessage::Clone()
{
    return new LoadSeededCharactersMessage(*this);
}

// From src/Messaging/0x007FBD90_LoadSeededCharactersMessage_InitType.cpp
// FUNCTION: 0x007FBD90
void LoadSeededCharactersMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007FBDB0_LoadSeededCharactersMessage_GetName.cpp
// FUNCTION: 0x007FBDB0
void *LoadSeededCharactersMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadSeededCharactersMessage");
    return &s_name;
}

Messages::ClassInfo UpdatePaperDollFromSeededCharacterMessage::s_classInfo = {-1, 0};
unsigned int UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard;

// From
// src/Messaging/0x007FBE40_UpdatePaperDollFromSeededCharacterMessage_GetType.cpp
// FUNCTION: 0x007FBE40
void *UpdatePaperDollFromSeededCharacterMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x007FBE70_UpdatePaperDollFromSeededCharacterMessage_Clone.cpp
// FUNCTION: 0x007FBE70
void *UpdatePaperDollFromSeededCharacterMessage::Clone()
{
    return new UpdatePaperDollFromSeededCharacterMessage(*this);
}

// From
// src/Messaging/0x007FBEE0_UpdatePaperDollFromSeededCharacterMessage_InitType.cpp
// FUNCTION: 0x007FBEE0
void UpdatePaperDollFromSeededCharacterMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x007FBF00_UpdatePaperDollFromSeededCharacterMessage_GetName.cpp
// FUNCTION: 0x007FBF00
void *UpdatePaperDollFromSeededCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdatePaperDollFromSeededCharacterMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void UpdatePaperDollFromSeededCharacterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&characterIndex);
}

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};

unsigned int CharGenStartMessage::GetType::s_guard;

// From src/Messaging/0x007FBF70_CharGenStartMessage_GetType.cpp
// FUNCTION: 0x007FBF70
void *CharGenStartMessage::GetType()
{
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard = CharGenStartMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBFB0_CharGenStartMessage_InitType.cpp
// FUNCTION: 0x007FBFB0
void CharGenStartMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// the exe folds this body with 0x007738C0
void CharGenStartMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
}

// From src/Messaging/0x007FC010_CharGenStartMessage_GetName.cpp
// FUNCTION: 0x007FC010
void *CharGenStartMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenStartMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenStartMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};

unsigned int CharGenEndMessage::GetType::s_guard;

// From src/Messaging/0x007FC080_CharGenEndMessage_GetType.cpp
// FUNCTION: 0x007FC080
void *CharGenEndMessage::GetType()
{
    if ((CharGenEndMessage::GetType::s_guard & 1) == 0)
    {
        CharGenEndMessage::GetType::s_guard = CharGenEndMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC0C0_CharGenEndMessage_InitType.cpp
// FUNCTION: 0x007FC0C0
void CharGenEndMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x007FC120
void PerformAbilityMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&abilityId);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
}

// the exe folds this body with 0x007FC120
void CharGenEndMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
    input->ReadUInt32(&confirmed);
}

// From src/Messaging/0x007FC160_CharGenEndMessage_GetName.cpp
// FUNCTION: 0x007FC160
void *CharGenEndMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenEndMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenEndMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenEndMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenEndMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CharGenAssignAttributeMessage::s_classInfo = {-1, 0};

unsigned int CharGenAssignAttributeMessage::GetType::s_guard;

// From src/Messaging/0x007FC1D0_CharGenAssignAttributeMessage_GetType.cpp
// FUNCTION: 0x007FC1D0
void *CharGenAssignAttributeMessage::GetType()
{
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC210_CharGenAssignAttributeMessage_InitType.cpp
// FUNCTION: 0x007FC210
void CharGenAssignAttributeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// the exe folds this body with 0x00773BD0
void CharGenAssignAttributeMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&attributeId);
    input->ReadInt32(&attributeDelta);
}

// From src/Messaging/0x007FC270_CharGenAssignAttributeMessage_GetName.cpp
// FUNCTION: 0x007FC270
void *CharGenAssignAttributeMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAttributeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAttributeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAttributeMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo CharGenAssignAbilityMessage::s_classInfo = {-1, 0};

unsigned int CharGenAssignAbilityMessage::GetType::s_guard;

// From src/Messaging/0x007FC2E0_CharGenAssignAbilityMessage_GetType.cpp
// FUNCTION: 0x007FC2E0
void *CharGenAssignAbilityMessage::GetType()
{
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAbilityMessage::GetType::s_guard = CharGenAssignAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC320_CharGenAssignAbilityMessage_InitType.cpp
// FUNCTION: 0x007FC320
void CharGenAssignAbilityMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x007FC380_CharGenAssignAbilityMessage_Read.cpp
// FUNCTION: 0x007FC380
void CharGenAssignAbilityMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt32(&creatureId);
    ((Messages::DataStream *)stream)->ReadInt32(&abilityId);
    ((Messages::DataStream *)stream)->ReadInt32(&abilityType);
}

// From src/Messaging/0x007FC3C0_CharGenAssignAbilityMessage_GetName.cpp
// FUNCTION: 0x007FC3C0
void *CharGenAssignAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAbilityMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAbilityMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAbilityMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ResetMessage::s_classInfo = {-1, 0};

unsigned int ResetMessage::GetType::s_guard;

// From src/Messaging/0x007FC430_ResetMessage_GetType.cpp
// FUNCTION: 0x007FC430
void *ResetMessage::GetType()
{
    if ((ResetMessage::GetType::s_guard & 1) == 0)
    {
        ResetMessage::GetType::s_guard = ResetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC470_ResetMessage_InitType.cpp
// FUNCTION: 0x007FC470
void ResetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x007FC4D0_ResetMessage_GetName.cpp
// FUNCTION: 0x007FC4D0
void *ResetMessage::GetName()
{
    static ECBase::ECString s_name(L"ResetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ResetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ResetMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x007FC540
bool GUI::GUICharGenBase::HandleMessage(const ResetMessage &)
{
    g_clientExoApp->NewSaveGame();
    return true;
}

// From src/Messaging/0x007FC550_CharGenStartMessage_Create.cpp
// FUNCTION: 0x007FC550
void *CharGenStartMessage::Create()
{
    CharGenStartMessage *result = 0;
    CharGenStartMessage *p = new CharGenStartMessage();
    result = p;
    return result;
}

// From src/Messaging/0x007FC5D0_ResetMessage_Create.cpp
// FUNCTION: 0x007FC5D0
void *ResetMessage::Create()
{
    return new ResetMessage();
}

// From src/Messaging/0x007FC630_CharGenEndMessage_Create.cpp
// FUNCTION: 0x007FC630
void *CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}

// From src/Messaging/0x007FC6B0_CharGenAssignAttributeMessage_Create.cpp
// FUNCTION: 0x007FC6B0
void *CharGenAssignAttributeMessage::Create()
{
    CharGenAssignAttributeMessage *p = new CharGenAssignAttributeMessage();
    return p;
}

// From src/Messaging/0x007FC730_CharGenAssignAbilityMessage_Create.cpp
// FUNCTION: 0x007FC730
void *CharGenAssignAbilityMessage::Create()
{
    return new CharGenAssignAbilityMessage();
}

// From src/Messaging/0x007FC7B0_AutoLevelUpMessage_Create.cpp
// FUNCTION: 0x007FC7B0
void *AutoLevelUpMessage::Create()
{
    return new AutoLevelUpMessage();
}

// From src/Messaging/0x007FC830_CharGenStartMessage_Clone.cpp
// FUNCTION: 0x007FC830
void *CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void *CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}

// From src/Messaging/0x007FC920_CharGenAssignAttributeMessage_Clone.cpp
// FUNCTION: 0x007FC920
void *CharGenAssignAttributeMessage::Clone()
{
    return new CharGenAssignAttributeMessage(*this);
}

// From src/Messaging/0x007FC9A0_CharGenAssignAbilityMessage_Clone.cpp
// FUNCTION: 0x007FC9A0
void *CharGenAssignAbilityMessage::Clone()
{
    return new CharGenAssignAbilityMessage(*this);
}

// From src/Messaging/0x007FCA20_ResetMessage_Clone.cpp
// FUNCTION: 0x007FCA20
void *ResetMessage::Clone()
{
    return new ResetMessage(*this);
}

// FUNCTION: 0x007FCA90
bool GUI::GUICharGenBase::HandleMessage(const CharGenEndMessage &message)
{
    CCModule *mod = g_clientExoApp->GetModule();
    if (mod != 0)
    {
        if (message.isLevelUp == 0)
        {
            GameModeController *h = g_clientExoApp->gameModeController;
            GameMode *d = h->modes[9];
            GameModeLoadingData *g = new GameModeLoadingData(7, &static_cast<GameModeLoading *>(d)->arrivalPoint);
            g_clientExoApp->SetGameMode(9, 1, g);
        }
        else
        {
            if (message.creatureId == g_clientExoApp->GetParty()->GetHero() && message.confirmed == 1)
            {
                SendTelemetry();
            }
        }
        ObjectId attr = mod->CGameObject_data.Get();
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = attr;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x3b;
        ev->SetInteger(0, message.isLevelUp);
        ev->SetInteger(1, message.confirmed);
        g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0)
        {
            if (g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCCreature *cr = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
                if (cr != 0)
                {
                    if (!cr->canLevelUp.Get() && message.creatureId == g_clientExoApp->GetParty()->GetHero() &&
                        message.confirmed == 1)
                    {
                        if (message.isLevelUp != 0)
                        {
                            g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                            goto L12;
                        }
                    }
                    else
                    {
                        if (message.isLevelUp != 0)
                            goto end;
                    }
                    g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                    IGUISystem *gs = g_clientExoApp->guiSystem;
                    if (gs != 0)
                    {
                        GUI::GUICharGen *sc = dynamic_cast<GUI::GUICharGen *>(gs->Scene(1));
                        if (sc != 0 && sc->paperdoll110 != 0)
                        {
                            sc->paperdoll110->UpdateCharacterPortrait();
                            GUI::WriteHeroStatsXml(sc->paperdoll110);
                        }
                    }
                }
            }
        }
    L12:
        if (message.isLevelUp == 0)
            g_clientExoApp->aiMaster->Update(0);
    }
end:
    ClearCreature(L"CharGenCreature");
    return true;
}

namespace GUI
{
#pragma warning(pop)

// FUNCTION: 0x007FCD90
bool GUICharGenBase::HandleMessage(const CharGenAssignAttributeMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x32;
    event->SetInteger(0, message.attributeId);
    event->SetInteger(1, message.attributeDelta);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x007FCE60
bool GUICharGenBase::HandleMessage(const CharGenAssignAbilityMessage &message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        ObjectId creator = module->CGameObject_data.Get();
        CScriptEvent *event = new CScriptEvent();
        event->creator = creator;
        event->SetObject(0, message.creatureId);
        event->type = 0x33;
        event->SetInteger(0, message.abilityId);
        // abilityType is the specialization flag (0 for a skill, talent, or spell).
        event->SetInteger(1, message.abilityType);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
        return true;
    }
    return false;
}

// FUNCTION: 0x007FCF60
bool GUICharGenBase::HandleMessage(const AutoLevelUpMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.value);
    event->type = 0x38;
    AIMaster *ai = g_clientExoApp->aiMaster;
    ai->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x007FD010
void GUICharGenBase::RegisterHandler_ResetMessage()
{
    ResetHandler *handler = new ResetHandler;
    LinkGameMessageClass<ResetMessage>(ResetMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &ResetMessage::s_classInfo, handler);
}

} // namespace GUI

template <> inline CharGenEndHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(
        static_cast<bool (GUI::GUICharGenBase::*)(const CharGenEndMessage &)>(&GUI::GUICharGenBase::HandleMessage));
}

// FUNCTION: 0x007FD0A0
void GUI::GUICharGenBase::RegisterHandler_CharGenEndMessage()
{
    CharGenEndHandler *handler = new CharGenEndHandler;
    LinkGameMessageClass<CharGenEndMessage>(CharGenEndMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenEndMessage::s_classInfo, handler);
}

// From
// src/GUI/0x007FD130_GUI_GUICharGenBase_RegisterHandler_CharGenAssignAttributeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAttributeMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    AttributeHandler;

template <> inline AttributeHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const ::CharGenAssignAttributeMessage &message)>(
        &GUI::GUICharGenBase::HandleMessage));
}

// FUNCTION: 0x007FD130
void GUI::GUICharGenBase::RegisterHandler_CharGenAssignAttributeMessage()
{
    AttributeHandler *h = new AttributeHandler();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(&s_classInfo, &CharGenAssignAttributeMessage::s_classInfo, h);
}

template <> inline AbilityHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const CharGenAssignAbilityMessage &)>(
        &GUI::GUICharGenBase::HandleMessage));
}

// FUNCTION: 0x007FD1C0
void GUI::GUICharGenBase::RegisterHandler_CharGenAssignAbilityMessage()
{
    AbilityHandler *handler = new AbilityHandler;
    LinkGameMessageClass<CharGenAssignAbilityMessage>(CharGenAssignAbilityMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenAssignAbilityMessage::s_classInfo,
                                                        handler);
}

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const ::AutoLevelUpMessage &message)>(
        &GUI::GUICharGenBase::HandleMessage));
}

// From
// src/GUI/0x007FD250_GUI_GUICharGenBase_RegisterHandler_AutoLevelUpMessage.cpp
// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler *h = new Handler;
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &AutoLevelUpMessage::s_classInfo, h);
}

// From src/GUI/0x007FD2E0_GUI_GUICharGenBase_RegisterMessageHandlers.cpp
// FUNCTION: 0x007FD2E0
void GUI::GUICharGenBase::RegisterMessageHandlers()
{
    static unsigned char s_registered;
    if (s_registered != 0)
    {
        return;
    }
    s_registered = 1;
    GUICharGenBase *self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_ResetMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenEndMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_AutoLevelUpMessage();
}

// FUNCTION: 0x007FD330 MessageFactoryRegistry::RegisterText<CharGenStartMessage>

// FUNCTION: 0x007FD3F0 MessageFactoryRegistry::RegisterText<ResetMessage>

// FUNCTION: 0x007FD4B0 MessageFactoryRegistry::RegisterText<CharGenEndMessage>

// FUNCTION: 0x007FD570 MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>

// FUNCTION: 0x007FD630 MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>

// FUNCTION: 0x007FD6F0 MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>

// FUNCTION: 0x007FD7B0 MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>

// FUNCTION: 0x007FD870 MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>

namespace GUI
{
// FUNCTION: 0x007FD930
GUICharGenBase::GUICharGenBase(const ECBase::ECString &name, int behaviourMask)
    : GUIScene(name, name, 3, behaviourMask, 0)
{
    field0xC0 = -1;
    RegisterMessageText<CharGenStartMessage>(L"CharGenStartMessage");
    RegisterMessageText<ResetMessage>(L"ResetMessage");
    RegisterMessageText<CharGenEndMessage>(L"CharGenEndMessage");
    RegisterMessageText<CharGenAssignAttributeMessage>(L"CharGenAssignAttributeMessage");
    RegisterMessageText<CharGenAssignAbilityMessage>(L"CharGenAssignAbilityMessage");
    RegisterMessageText<AutoLevelUpMessage>(L"AutoLevelUpMessage");
    RegisterMessageText<LoadSeededCharactersMessage>(L"LoadSeededCharactersMessage");
    RegisterMessageText<UpdatePaperDollFromSeededCharacterMessage>(L"UpdatePaperDollFromSeededCharacterMessage");
}

// the exe folds this body with GUI::GUIArmyControl::OnShow (0x0072B2A0)
void GUICharGenBase::OnShow()
{
    GUIScene::OnShow();
}

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUICharGenBase::Close()
{
    GUIScene::Close();
}
} // namespace GUI
