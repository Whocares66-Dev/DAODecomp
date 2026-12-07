// The original translation unit of the object 0x00734360..0x0073BF30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Math/MathEpsilon.h"
#include "SmartData/Attribute.h"
#include "Messages/MessageFactoryRegistry.h"

template <> SmartData::Attribute<bool>::Attribute(const bool &) throw();
template <> SmartData::Attribute<int>::Attribute(const int &) throw();
template <> SmartData::Attribute<int>::~Attribute();
template <> SmartData::Attribute<unsigned int>::Attribute(const unsigned int &) throw();
template <> SmartData::Attribute<unsigned int>::~Attribute();
template <> SmartData::Attribute<float>::Attribute(const float &) throw();
template <> SmartData::Attribute<float>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<ECBase::ECString>::~Attribute();
typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> CharGenMessageFactoryMap;
template <> void CharGenMessageFactoryMap::_Mylist::_Incsize(CharGenMessageFactoryMap::_Mylist::size_type);

#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CharGenStartMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "GUI/GUICharGen.h"
#include "GameModeController.h"
#include "CCParty.h"
#include "SaveGame.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

namespace Online
{
void __cdecl UploadCharacterInfo(bool silent);

}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    ImportHeroHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenStartAppearanceHandler;

#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
#include "CharGenUpdateBeardMessage.h"

Messages::ClassInfo CharGenUpdateBeardMessage::s_classInfo = {-1, 0};

unsigned int CharGenUpdateBeardMessage::GetType::s_guard;

#include "CRules.h"
#include "Graphics/IBaseObject.h"
#include "GameModeCharGen.h"
#include "IGUISystem.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"
#include "CharGenResetCreatureMessage.h"
#include "CCPlayer.h"
#include "SaveLoadProxy.h"
#include "SmartData/CustomPolicyHelpers/MemberGetterFunctor.h"
#include "SmartData/CustomPolicyHelpers/MemberSetterFunctor.h"
#include "SmartData/AttributeFormatters.h"
#include "String/String.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

// Defined in src/Data/Attribute.cpp; keep body unseen here so VC8 does not CSE GetValueAddress calls.
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();

// Defined in src/Data/SmartData_Funcs.cpp (0x0073B270).
template <>
ECBase::ECString SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText();

Messages::ClassInfo GUI::GUICharGen::s_classInfo = {-1, 0};

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenStartHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectGenderMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenGenderHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectRaceMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenRaceHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectClassMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenClassHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectSpecializationMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenSpecHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectBackgroundMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenBgHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectNameMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenNameHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUpdateBeardMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenBeardHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUploadInfoMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenUploadHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSaveInfoMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenSaveHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenResetCreatureMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenResetHandler;

namespace GUI
{
bool __fastcall HasSavedPlayerMorph(GUIPaperdoll *paperdoll);

}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, SmartData::SmartObject *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(hash, object);
    tm->tokens.SetMemberName((void *)&name, hash);
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

__forceinline void CharGenBeardCall(GUI::AppearanceSliderGroup **g, int arg)
{
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        *sub = &(*g)->sub;
    sub->Set(arg != 0);
    sub->NotifyObservers();
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenAppearanceAndSoundHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    UpdateHeroAppearanceHandler;

Messages::ClassInfo CharGenResetCreatureMessage::s_classInfo = {-1, 0};

unsigned int CharGenResetCreatureMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectGenderMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectGenderMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectRaceMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectRaceMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectClassMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectClassMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectSpecializationMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectSpecializationMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectBackgroundMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectBackgroundMessage::GetType::s_guard;

Messages::ClassInfo CharGenStartAppearanceSceneMessage::s_classInfo = {-1, 0};

int CharGenStartAppearanceSceneMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectAppearanceAndSoundSetMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard;

Messages::ClassInfo CharGenSelectNameMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectNameMessage::GetType::s_guard;

Messages::ClassInfo CharGenUploadInfoMessage::s_classInfo = {-1, 0};

unsigned int CharGenUploadInfoMessage::GetType::s_guard;

Messages::ClassInfo CharGenSaveInfoMessage::s_classInfo = {-1, 0};

unsigned int CharGenSaveInfoMessage::GetType::s_guard;

// From src/GUI/0x00734360_GUI_IPaperdollLister_IPaperdollLister.cpp
// FUNCTION: 0x00734360
inline GUI::IPaperdollLister::~IPaperdollLister()
{
}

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

// From src/Messaging/0x007343E0_UpdateHeroAppearanceMessage_GetType.cpp
// FUNCTION: 0x007343E0
void *UpdateHeroAppearanceMessage::GetType()
{
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard = UpdateHeroAppearanceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734420_ImportHeroMessage_GetType.cpp
// FUNCTION: 0x00734420
void *ImportHeroMessage::GetType()
{
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard = ImportHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734460_CharGenUpdateBeardMessage_GetType.cpp
// FUNCTION: 0x00734460
void *CharGenUpdateBeardMessage::GetType()
{
    if ((CharGenUpdateBeardMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUpdateBeardMessage::GetType::s_guard = CharGenUpdateBeardMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007344A0
inline CharGenUpdateBeardMessage::CharGenUpdateBeardMessage()
{
    beardValue = 0;
}

// From src/Messaging/0x007344C0_CharGenUpdateBeardMessage_InitType.cpp
// FUNCTION: 0x007344C0
void CharGenUpdateBeardMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// FUNCTION: 0x00734520
void CharGenUpdateBeardMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&beardValue);
}

// FUNCTION: 0x00734560
GUI::GUICharGen::SliderEntry::SliderEntry(const SliderEntry &src)
    : sliderId(src.sliderId), label(src.label), setter(src.setter), getter(src.getter), isInteger(src.isInteger),
      rangeMin(src.rangeMin), rangeMax(src.rangeMax)
{
}

// FUNCTION: 0x007345D0
GUI::GUICharGen::SliderEntry &GUI::GUICharGen::SliderEntry::operator=(const SliderEntry &src)
{
    sliderId = src.sliderId;
    src.label.CopyTo(&label);
    setter = src.setter;
    getter = src.getter;
    isInteger = src.isInteger;
    rangeMin = src.rangeMin;
    rangeMax = src.rangeMax;
    return *this;
}

// From src/Messaging/0x007346E0_CharGenResetCreatureMessage_GetType.cpp
// FUNCTION: 0x007346E0
void *CharGenResetCreatureMessage::GetType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734720_CharGenResetCreatureMessage_InitType.cpp
// FUNCTION: 0x00734720
void CharGenResetCreatureMessage::InitType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00734780_CharGenResetCreatureMessage_GetName.cpp
// FUNCTION: 0x00734780
void *CharGenResetCreatureMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenResetCreatureMessage");
    return &s_name;
}

// From
// src/Messaging/0x007347F0_CharGenSelectGenderMessage_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x007347F0
inline CharGenSelectGenderMessage::CharGenSelectGenderMessage()
{
    creatureId = 0;
    previousGenderId = 0;
    genderId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734810_CharGenSelectGenderMessage_GetType.cpp
// FUNCTION: 0x00734810
void *CharGenSelectGenderMessage::GetType()
{
    if ((CharGenSelectGenderMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectGenderMessage::GetType::s_guard = CharGenSelectGenderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734850_CharGenSelectGenderMessage_InitType.cpp
// FUNCTION: 0x00734850
void CharGenSelectGenderMessage::InitType()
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

// From src/Messaging/0x007348B0_CharGenSelectGenderMessage_GetName.cpp
// FUNCTION: 0x007348B0
void *CharGenSelectGenderMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectGenderMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectGenderMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectGenderMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectGenderMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectGenderMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00734D50
void CharGenSelectGenderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousGenderId);
    input->ReadUInt32(&genderId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// From
// src/Messaging/0x00734920_CharGenSelectRaceMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00734920
inline CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    creatureId = 0;
    previousRaceId = 0;
    raceId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734940_CharGenSelectRaceMessage_GetType.cpp
// FUNCTION: 0x00734940
void *CharGenSelectRaceMessage::GetType()
{
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectRaceMessage::GetType::s_guard = CharGenSelectRaceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734980_CharGenSelectRaceMessage_InitType.cpp
// FUNCTION: 0x00734980
void CharGenSelectRaceMessage::InitType()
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

// From src/Messaging/0x007349E0_CharGenSelectRaceMessage_GetName.cpp
// FUNCTION: 0x007349E0
void *CharGenSelectRaceMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectRaceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectRaceMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectRaceMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectRaceMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectRaceMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00734D50
void CharGenSelectRaceMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousRaceId);
    input->ReadUInt32(&raceId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// From
// src/Messaging/0x00734A50_CharGenSelectClassMessage_CharGenSelectClassMessage.cpp
// FUNCTION: 0x00734A50
inline CharGenSelectClassMessage::CharGenSelectClassMessage()
    : creatureId(0), previousClassId(0), classId(0), rebuildPaperdoll(0)
{
}

// From src/Messaging/0x00734A70_CharGenSelectClassMessage_GetType.cpp
// FUNCTION: 0x00734A70
void *CharGenSelectClassMessage::GetType()
{
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard = CharGenSelectClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734AB0_CharGenSelectClassMessage_InitType.cpp
// FUNCTION: 0x00734AB0
void CharGenSelectClassMessage::InitType()
{
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard = CharGenSelectClassMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00734B10_CharGenSelectClassMessage_GetName.cpp
// FUNCTION: 0x00734B10
void *CharGenSelectClassMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectClassMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectClassMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectClassMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectClassMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectClassMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00734D50
void CharGenSelectClassMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousClassId);
    input->ReadUInt32(&classId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// From src/Messaging/0x00734B80_CharGenSelectSpecializationMessage_GetType.cpp
// FUNCTION: 0x00734B80
void *CharGenSelectSpecializationMessage::GetType()
{
    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectSpecializationMessage::GetType::s_guard = CharGenSelectSpecializationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734BC0_CharGenSelectSpecializationMessage_InitType.cpp
// FUNCTION: 0x00734BC0
void CharGenSelectSpecializationMessage::InitType()
{
    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectSpecializationMessage::GetType::s_guard = CharGenSelectSpecializationMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00734C20_CharGenSelectSpecializationMessage_GetName.cpp
// FUNCTION: 0x00734C20
void *CharGenSelectSpecializationMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectSpecializationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectSpecializationMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenSelectSpecializationMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectSpecializationMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectSpecializationMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectSpecializationMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007FC120
void CharGenSelectSpecializationMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&specializationId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// From
// src/Messaging/0x00734C90_CharGenSelectBackgroundMessage_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00734C90
inline CharGenSelectBackgroundMessage::CharGenSelectBackgroundMessage()
{
    creatureId = 0;
    previousBackgroundId = 0;
    backgroundId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734CB0_CharGenSelectBackgroundMessage_GetType.cpp
// FUNCTION: 0x00734CB0
void *CharGenSelectBackgroundMessage::GetType()
{
    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectBackgroundMessage::GetType::s_guard = CharGenSelectBackgroundMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734CF0_CharGenSelectBackgroundMessage_InitType.cpp
// FUNCTION: 0x00734CF0
void CharGenSelectBackgroundMessage::InitType()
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

// FUNCTION: 0x00734D50
void CharGenSelectBackgroundMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousBackgroundId);
    input->ReadUInt32(&backgroundId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// From src/Messaging/0x00734DA0_CharGenSelectBackgroundMessage_GetName.cpp
// FUNCTION: 0x00734DA0
void *CharGenSelectBackgroundMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectBackgroundMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectBackgroundMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenSelectBackgroundMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectBackgroundMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectBackgroundMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectBackgroundMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00734E10_CharGenStartAppearanceSceneMessage_GetType.cpp
// FUNCTION: 0x00734E10
void *CharGenStartAppearanceSceneMessage::GetType()
{
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard = CharGenStartAppearanceSceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734E50_CharGenStartAppearanceSceneMessage_InitType.cpp
// FUNCTION: 0x00734E50
void CharGenStartAppearanceSceneMessage::InitType()
{
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard = CharGenStartAppearanceSceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00734EB0_CharGenStartAppearanceSceneMessage_GetName.cpp
// FUNCTION: 0x00734EB0
void *CharGenStartAppearanceSceneMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartAppearanceSceneMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenStartAppearanceSceneMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartAppearanceSceneMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartAppearanceSceneMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenStartAppearanceSceneMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void CharGenStartAppearanceSceneMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&initializeDefaultAppearance);
    input->ReadUInt32(&skipDefaultAppearance);
}

// From
// src/Messaging/0x00734F20_CharGenSelectAppearanceAndSoundSetMessage_CharGenSelectAppearanceAndSoundSetMess.cpp
// FUNCTION: 0x00734F20
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage()
    : Messages::GameMessage(), creatureId(0), appearanceId(0)
{
}

// From
// src/Messaging/0x00734F80_CharGenSelectAppearanceAndSoundSetMessage_GetType.cpp
// FUNCTION: 0x00734F80
void *CharGenSelectAppearanceAndSoundSetMessage::GetType()
{
    if ((CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard =
            CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00734FC0_CharGenSelectAppearanceAndSoundSetMessage_InitType.cpp
// FUNCTION: 0x00734FC0
void CharGenSelectAppearanceAndSoundSetMessage::InitType()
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

// From
// src/Messaging/0x00735020_CharGenSelectAppearanceAndSoundSetMessage_Read.cpp
// FUNCTION: 0x00735020
void CharGenSelectAppearanceAndSoundSetMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt32(&this->creatureId);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->appearanceId);
    ((Messages::DataStream *)stream)->ReadString(&this->name);
}

// From
// src/Messaging/0x00735060_CharGenSelectAppearanceAndSoundSetMessage_GetName.cpp
// FUNCTION: 0x00735060
void *CharGenSelectAppearanceAndSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectAppearanceAndSoundSetMessage");
    return &s_name;
}

// From src/Messaging/0x007350D0_CharGenSelectAppearanceAndSoundSetMessage_CharGenSelectAppearanceAndSoundSetMess.cpp
// FUNCTION: 0x007350D0
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage(
    const CharGenSelectAppearanceAndSoundSetMessage &other)
    : Messages::GameMessage(other), creatureId(other.creatureId), appearanceId(other.appearanceId), name(other.name)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectAppearanceAndSoundSetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectAppearanceAndSoundSetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectAppearanceAndSoundSetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectAppearanceAndSoundSetMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x007351A0_CharGenSelectNameMessage_GetType.cpp
// FUNCTION: 0x007351A0
void *CharGenSelectNameMessage::GetType()
{
    if ((CharGenSelectNameMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectNameMessage::GetType::s_guard = CharGenSelectNameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007351E0_CharGenSelectNameMessage_InitType.cpp
// FUNCTION: 0x007351E0
void CharGenSelectNameMessage::InitType()
{
    if ((CharGenSelectNameMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectNameMessage::GetType::s_guard = CharGenSelectNameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00735240_CharGenSelectNameMessage_GetName.cpp
// FUNCTION: 0x00735240
void *CharGenSelectNameMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectNameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectNameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectNameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectNameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectNameMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void CharGenSelectNameMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&creatureId);
}

// From src/Messaging/0x007352B0_CharGenUploadInfoMessage_GetType.cpp
// FUNCTION: 0x007352B0
void *CharGenUploadInfoMessage::GetType()
{
    if ((CharGenUploadInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUploadInfoMessage::GetType::s_guard = CharGenUploadInfoMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007352F0_CharGenUploadInfoMessage_InitType.cpp
// FUNCTION: 0x007352F0
void CharGenUploadInfoMessage::InitType()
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

// From src/Messaging/0x00735350_CharGenUploadInfoMessage_GetName.cpp
// FUNCTION: 0x00735350
void *CharGenUploadInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenUploadInfoMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenUploadInfoMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUploadInfoMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUploadInfoMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenUploadInfoMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x007353C0_CharGenSaveInfoMessage_GetType.cpp
// FUNCTION: 0x007353C0
void *CharGenSaveInfoMessage::GetType()
{
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard = CharGenSaveInfoMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00735400_CharGenSaveInfoMessage_InitType.cpp
// FUNCTION: 0x00735400
void CharGenSaveInfoMessage::InitType()
{
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard = CharGenSaveInfoMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00735460_CharGenSaveInfoMessage_GetName.cpp
// FUNCTION: 0x00735460
void *CharGenSaveInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSaveInfoMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSaveInfoMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSaveInfoMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSaveInfoMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSaveInfoMessage::vf20(int, int, int, int)
{
}

// From src/GUI/0x007354D0_GUI_GUICharGen_OnShow.cpp
// FUNCTION: 0x007354D0
void GUI::GUICharGen::OnShow()
{
    if (paperdoll110 != 0)
    {
        delete paperdoll110;
        paperdoll110 = 0;
    }
    paperdoll110 = new GUIPaperdoll(-1, -1);
    paperdoll110->RegisterTokens();
    paperdoll110->RegisterClass();
    paperdoll110->lister2d0 = (IPaperdollLister *)this;
    GUIScene::OnShow();
    paperdoll110->SetMode(1);
    CCCreature *c = g_clientExoApp->GetCreatureById(field0xC0);
    if (c != 0)
    {
        c->ReleasePortrait();
        c->modelBuildAllowed = false;
        paperdoll110->SetCreature(c, true, true, 0);
    }
}

// From src/GUI/0x007355D0_GUI_GUICharGen_Close.cpp
// FUNCTION: 0x007355D0
void GUI::GUICharGen::Close()
{
    GUIScene::Close();
    if (beardSliderObserver != 0)
    {
        beardSliderObserver->StopObservingAll();
        if (beardSliderObserver != 0)
        {
            delete beardSliderObserver;
        }
        beardSliderObserver = 0;
    }
    if (paperdoll110 != 0)
    {
        paperdoll110->ShutdownInstance();
        paperdoll110->BindToMovie(0);
        paperdoll110->UnregisterToken();
        if (paperdoll110 != 0)
        {
            delete paperdoll110;
        }
        paperdoll110 = 0;
    }
    ClearToken(L"CharGenCreature");
    CCCreature *c = g_clientExoApp->GetCreatureById(field0xC0);
    if (c != 0)
    {
        c->UpdatePortrait();
    }
}

// From src/GUI/0x007356F0_GUI_GUICharGen_RebuildPaperCreature.cpp
// FUNCTION: 0x007356F0
void GUI::GUICharGen::RebuildPaperCreature(int arg)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(field0xC0);
    if (paperdoll110 != 0 && creature != 0)
    {
        if (!HasSavedPlayerMorph(paperdoll110))
        {
            creature->modelBuildAllowed = false;
            paperdoll110->SetCreature(creature, true, true, arg);
        }
    }
}

// From src/Messaging/0x00735740_CharGenUpdateBeardMessage_Clone.cpp
// FUNCTION: 0x00735740
void *CharGenUpdateBeardMessage::Clone()
{
    return new CharGenUpdateBeardMessage(*this);
}

// From src/Messaging/0x007357B0_CharGenUpdateBeardMessage_GetName.cpp
// FUNCTION: 0x007357B0
void *CharGenUpdateBeardMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenUpdateBeardMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenUpdateBeardMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenUpdateBeardMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00735B30_CharGenResetCreatureMessage_Create.cpp
// FUNCTION: 0x00735820 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <>
bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::Get() const throw();

// FUNCTION: 0x00735860
template <>
inline SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                            SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x007358C0
template <>
inline SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                            SmartData::ObserverNotification> *
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(
    bool newValue)
{
    __assume(this != 0);
    SmartData::InternalStorage<bool> *storage = static_cast<SmartData::InternalStorage<bool> *>(this);
    if (storage->value != newValue)
    {
        storage->value = newValue;
        ObserverNotification::TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x007358E0
template <>
inline double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::GetNumber()
{
    return static_cast<double>(Get());
}

// FUNCTION: 0x00735900
template <>
inline bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>::SetFromAttribute(void *other)
{
    SmartData::IAttribute *o = static_cast<SmartData::IAttribute *>(other);
    if (GetTypeTag() == o->GetTypeTag())
    {
        Set(static_cast<Attribute *>(other)->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735990
template <>
inline SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x007359F0
template <>
float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::Get() const throw()
{
    return getter->Call();
}

// FUNCTION: 0x00735A00
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> *
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(
    float value)
{
    if (getter->Call() != value)
    {
        setter->Call(value);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00735A50
template <>
double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x00735A60
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromAttribute(void *other)
{
    Attribute *attribute = static_cast<Attribute *>(other);
    int *type = attribute->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(attribute->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735AB0
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    Get();
    return false;
}

// FUNCTION: 0x00735AC0
template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    Get();
    return 0;
}

// FUNCTION: 0x00735AD0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}

// FUNCTION: 0x00735AE0
template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    getter->Call();
    return 0;
}

// FUNCTION: 0x00735B30
void *CharGenResetCreatureMessage::Create()
{
    return new CharGenResetCreatureMessage();
}

// From src/Messaging/0x00735B90_CharGenSelectGenderMessage_Create.cpp
// FUNCTION: 0x00735B90
void *CharGenSelectGenderMessage::Create()
{
    return new CharGenSelectGenderMessage();
}

// From src/Messaging/0x00735C10_CharGenSelectRaceMessage_Create.cpp
// FUNCTION: 0x00735C10
void *CharGenSelectRaceMessage::Create()
{
    return new CharGenSelectRaceMessage();
}

// From src/Messaging/0x00735C90_CharGenSelectClassMessage_Create.cpp
// FUNCTION: 0x00735C90
void *CharGenSelectClassMessage::Create()
{
    return new CharGenSelectClassMessage();
}

// From src/Messaging/0x00735D10_CharGenSelectSpecializationMessage_Create.cpp
// FUNCTION: 0x00735D10
void *CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}

// From src/Messaging/0x00735D90_CharGenSelectBackgroundMessage_Create.cpp
// FUNCTION: 0x00735D90
void *CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage *p = new CharGenSelectBackgroundMessage();
    return p;
}

// From src/Messaging/0x00735E10_CharGenStartAppearanceSceneMessage_Create.cpp
// FUNCTION: 0x00735E10
void *CharGenStartAppearanceSceneMessage::Create(void)
{
    return new CharGenStartAppearanceSceneMessage();
}

// From
// src/Messaging/0x00735E90_CharGenSelectAppearanceAndSoundSetMessage_Create.cpp
// FUNCTION: 0x00735E90
void *CharGenSelectAppearanceAndSoundSetMessage::Create()
{
    return new CharGenSelectAppearanceAndSoundSetMessage();
}

// From src/Messaging/0x00735F00_CharGenSelectNameMessage_Create.cpp
// FUNCTION: 0x00735F00
void *CharGenSelectNameMessage::Create()
{
    return new CharGenSelectNameMessage();
}

// From src/Messaging/0x00735F80_CharGenUploadInfoMessage_Create.cpp
// FUNCTION: 0x00735F80
Messages::Message *CharGenUploadInfoMessage::Create()
{
    return new CharGenUploadInfoMessage();
}

// From src/Messaging/0x00735FE0_CharGenSaveInfoMessage_Create.cpp
// FUNCTION: 0x00735FE0
Messages::Message *CharGenSaveInfoMessage::Create()
{
    return new CharGenSaveInfoMessage();
}

// FUNCTION: 0x00736040
template <> float SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Call()
{
    struct TypedFunctor
    {
        void *vtable;
        GUI::GUIPaperdoll *object;
        float (GUI::GUIPaperdoll::*member)();
    };
    union {
        MemberGetterFunctor *self;
        TypedFunctor *typed;
    } view;
    view.self = this;
    return (view.typed->object->*view.typed->member)();
}

// FUNCTION: 0x00736050
template <> void SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Call(float value)
{
    fn((char *)obj + adj, value);
}

// From src/Messaging/0x00736140_CharGenResetCreatureMessage_Clone.cpp
// FUNCTION: 0x00736140
void *CharGenResetCreatureMessage::Clone()
{
    return new CharGenResetCreatureMessage(*this);
}

// From src/Messaging/0x007361B0_CharGenSelectGenderMessage_Clone.cpp
// FUNCTION: 0x007361B0
void *CharGenSelectGenderMessage::Clone()
{
    return new CharGenSelectGenderMessage(*this);
}

// From src/Messaging/0x00736230_CharGenSelectRaceMessage_Clone.cpp
// FUNCTION: 0x00736230
void *CharGenSelectRaceMessage::Clone()
{
    return new CharGenSelectRaceMessage(*this);
}

// From src/Messaging/0x007362B0_CharGenSelectClassMessage_Clone.cpp
// FUNCTION: 0x007362B0
void *CharGenSelectClassMessage::Clone()
{
    return new CharGenSelectClassMessage(*this);
}

// From src/Messaging/0x00736330_CharGenSelectSpecializationMessage_Clone.cpp
// FUNCTION: 0x00736330
void *CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}

// From src/Messaging/0x007363B0_CharGenSelectBackgroundMessage_Clone.cpp
// FUNCTION: 0x007363B0
void *CharGenSelectBackgroundMessage::Clone()
{
    return new CharGenSelectBackgroundMessage(*this);
}

// From src/Messaging/0x00736430_CharGenStartAppearanceSceneMessage_Clone.cpp
// FUNCTION: 0x00736430
void *CharGenStartAppearanceSceneMessage::Clone()
{
    return new CharGenStartAppearanceSceneMessage(*this);
}

// From
// src/Messaging/0x007364A0_CharGenSelectAppearanceAndSoundSetMessage_Clone.cpp
// FUNCTION: 0x007364A0
void *CharGenSelectAppearanceAndSoundSetMessage::Clone()
{
    return new CharGenSelectAppearanceAndSoundSetMessage(*this);
}

// From src/Messaging/0x00736530_CharGenSelectNameMessage_Clone.cpp
// FUNCTION: 0x00736530
void *CharGenSelectNameMessage::Clone()
{
    return new CharGenSelectNameMessage(*this);
}

// From src/Messaging/0x007365A0_CharGenUploadInfoMessage_Clone.cpp
// FUNCTION: 0x007365A0
void *CharGenUploadInfoMessage::Clone()
{
    return new CharGenUploadInfoMessage(*this);
}

// From src/Messaging/0x00736610_CharGenSaveInfoMessage_Clone.cpp
// FUNCTION: 0x00736610
void *CharGenSaveInfoMessage::Clone()
{
    return new CharGenSaveInfoMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenResetCreatureMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenResetCreatureMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenResetCreatureMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenResetCreatureMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenResetCreatureMessage::vf20(int, int, int, int)
{
}

// From src/GUI/0x00736680_GUI_GUICharGen_HandleMessage_CharGenStartMessage.cpp
// FUNCTION: 0x00736680
bool GUI::GUICharGen::HandleMessage_CharGenStartMessage(int *msg)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->RefreshSourceCreature();
    }
    unsigned int attr = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        attr = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = attr;
    ev->SetObject(0, msg[1]);
    ev->type = 0x2c;
    ev->SetInteger(0, msg[2]);
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    return true;
}

// From
// src/GUI/0x00736760_GUI_GUICharGen_HandleMessage_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x00736760
bool GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage(const void *msg)
{
    const CharGenSelectGenderMessage &message = *static_cast<const CharGenSelectGenderMessage *>(msg);
    unsigned int value = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        value = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = value;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x36;
    ev->SetInteger(0, message.genderId);
    g_clientExoApp->aiMaster->DeliverNow(value, value, 10, ev);
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(0);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736860_GUI_GUICharGen_HandleMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00736860
bool GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage(int *msg)
{
    const CharGenSelectRaceMessage &message = *reinterpret_cast<const CharGenSelectRaceMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        creator = module->CGameObject_data.Get();
    }
    if (message.previousRaceId != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2e;
        ev->SetInteger(0, message.previousRaceId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.raceId != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2e;
        ev->SetInteger(0, message.raceId);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(1);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x007369F0_GUI_GUICharGen_HandleMessage_CharGenSelectClassMessage.cpp
// FUNCTION: 0x007369F0
bool GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage(int *msg)
{
    const CharGenSelectClassMessage &message = *reinterpret_cast<const CharGenSelectClassMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.previousClassId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2f;
        ev->SetInteger(0, message.previousClassId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.classId != 0)
    {
        CScriptEvent *ev2 = new CScriptEvent();
        ev2->creator = creator;
        ev2->SetObject(0, message.creatureId);
        ev2->type = 0x2f;
        ev2->SetInteger(0, message.classId);
        ev2->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev2);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(2);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736B80_GUI_GUICharGen_HandleMessage_CharGenSelectSpecializationMessage.cpp
// FUNCTION: 0x00736B80
bool GUI::GUICharGen::HandleMessage_CharGenSelectSpecializationMessage(const void *msg)
{
    const CharGenSelectSpecializationMessage &message = *static_cast<const CharGenSelectSpecializationMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.specializationId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x34;
        ev->SetInteger(0, message.specializationId);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(4);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736C80_GUI_GUICharGen_HandleMessage_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00736C80
bool GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage(int *msg)
{
    const CharGenSelectBackgroundMessage &message = *reinterpret_cast<const CharGenSelectBackgroundMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.previousBackgroundId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x37;
        ev->SetInteger(0, message.previousBackgroundId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.backgroundId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x37;
        ev->SetInteger(0, message.backgroundId);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(3);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736E10_GUI_GUICharGen_HandleMessage_CharGenSelectAppearanceAndSoundSetMessage.cpp
// FUNCTION: 0x00736E10
bool GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(const void *msg)
{
    const CharGenSelectAppearanceAndSoundSetMessage &message =
        *static_cast<const CharGenSelectAppearanceAndSoundSetMessage *>(msg);
    unsigned int attr = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        attr = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = attr;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x30;
    ev->SetString(0, &message.name);
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    if (paperdoll110 != 0)
    {
        paperdoll110->SavePortraitSettingsToPlayerChar();
        paperdoll110->CommitHeadMorph();
    }
    return true;
}

// From
// src/GUI/0x00736F00_GUI_GUICharGen_HandleMessage_CharGenSelectNameMessage.cpp
// FUNCTION: 0x00736F00
bool GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage(const void *msg)
{
    const CharGenSelectNameMessage &message = *static_cast<const CharGenSelectNameMessage *>(msg);
    unsigned int pvVar4 = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        pvVar4 = m->CGameObject_data.Get();
    }
    ECBase::ECString *playerName = attrE8.GetValueAddress();
    if (playerName->empty())
    {
        *attrE8.GetValueAddress() = "Hero";
        attrE8.NotifyObservers();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = pvVar4;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x31;
    ev->SetString(0, attrE8.GetValueAddress());
    g_clientExoApp->aiMaster->DeliverNow(pvVar4, pvVar4, 10, ev);
    CClientExoApp *app = g_clientExoApp;
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    app->GetParty()->SetHero(creature);
    return true;
}

template <>
inline GUI::AppearanceSlider<float> *&ECBase::ECDynArray<GUI::AppearanceSlider<float> *>::operator[](unsigned int n)
{
    if (n < InlineSize())
        return CheckedAt(n);
    return s_default;
}

template <>
inline GUI::AppearanceSliderGroup *&ECBase::ECDynArray<GUI::AppearanceSliderGroup *>::operator[](unsigned int n)
{
    if (n < InlineSize())
        return CheckedAt(n);
    return s_default;
}

// From
// src/GUI/0x00737050_GUI_GUICharGen_HandleMessage_CharGenUpdateBeardMessage.cpp
// FUNCTION: 0x00737050
bool GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage &msg)
{
    int idx = beardSliderIndex;
    if (idx >= 0)
    {
        ECBase::ECDynArray<AppearanceSlider<float> *> *h = attr134.GetValueAddress();
        AppearanceSlider<float> **p = &(*h)[idx];
        float v = (*p)->attr9c.Get();
        if (v > Math::EPSILON)
        {
            ECBase::ECDynArray<AppearanceSliderGroup *> *h2 = attr118.GetValueAddress();
            GUI::AppearanceSliderGroup **g;
            g = &(*h2)[5];
            SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification> *sub = &(*g)->sub;
            sub->Set(false);
            sub->NotifyObservers();
            g = &(*h2)[6];
            CharGenBeardCall(g, 0);
            return true;
        }
    }
    ECBase::ECDynArray<AppearanceSliderGroup *> *h3 = attr118.GetValueAddress();
    GUI::AppearanceSliderGroup **g3;
    g3 = &(*h3)[5];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        *sub = &(*g3)->sub;
    sub->Set(true);
    sub->NotifyObservers();
    g3 = &(*h3)[6];
    CharGenBeardCall(g3, 1);
    return true;
}

// From
// src/GUI/0x007371C0_GUI_GUICharGen_HandleMessage_CharGenSaveInfoMessage.cpp
// FUNCTION: 0x007371C0
bool GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage(void *msg)
{
    GameModeCharGen *charGen = (GameModeCharGen *)g_clientExoApp->GetGameModeController()->modes[11];
    if (charGen)
    {
        g_clientExoApp->GetGUISystem()->ShowScene(0x24);
        SaveGame *save = g_clientExoApp->saveGame;
        if (save && save->CreateCharacterFolder())
        {
            charGen->RefreshPaperdoll();
        }
        CCCreature *hero = GetHeroCreature(g_clientExoApp);
        ECBase::ECString heroName =
            hero ? *hero->nameAttribute.GetValueAddress()->GetText() : ECBase::ECString(L"Hero");
        ECBase::ECString folder = FindAlias(L"PLAYERS").c_str() + save->characterFolderName;
        paperdoll110->WriteCharFile(folder + "\\" + heroName + L".chr");
        g_clientExoApp->GetGUISystem()->CloseScene(0x24);
    }
    return true;
}

template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(const LocString &);
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &);
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(const float &);
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);

namespace
{
__forceinline void RegisterGroup(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member,
                                 unsigned int &key)
{
    key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

// FUNCTION: 0x00737460
GUI::AppearanceSlider<float>::AppearanceSlider(unsigned int group, const TlkString *name, float value, bool integral,
                                               float min, float max)
    : attr58(reinterpret_cast<const unsigned char &>(group)), attr68(*static_cast<const LocString *>(name)),
      attr9c(value), attrb0(min), attrc0(max), attrd0(reinterpret_cast<bool &>(group) = true), attre0(integral)
{
    RegisterGroup(this, L"Group", &attr58, group);
    RegisterMember(this, L"Name", &attr68);
    RegisterMember(this, L"Value", &attr9c);
    RegisterMember(this, L"Min", &attrb0);
    RegisterMember(this, L"Max", &attrc0);
    RegisterMember(this, L"Enabled", &attrd0);
    RegisterMember(this, L"Integral", &attre0);
}

// FUNCTION: 0x00737820
GUI::AppearanceSlider<float>::~AppearanceSlider()
{
}

template <> inline CharGenStartHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenStartMessage);
}

template <> inline CharGenGenderHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage);
}

template <> inline CharGenRaceHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage);
}

template <> inline CharGenClassHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage);
}

template <> inline CharGenSpecHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectSpecializationMessage);
}

template <> inline CharGenBgHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage);
}

template <> inline CharGenAppearanceAndSoundHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage);
}

template <> inline CharGenNameHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage);
}

template <> inline CharGenBeardHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage);
}

template <> inline CharGenUploadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage);
}

template <> inline CharGenSaveHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage);
}

// From
// src/GUI/0x00737910_GUI_GUICharGen_RegisterHandler_CharGenStartMessage.cpp
// FUNCTION: 0x00737910
void GUI::GUICharGen::RegisterHandler_CharGenStartMessage()
{
    CharGenStartHandler *h = new CharGenStartHandler;
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenStartMessage::s_classInfo, h);
}

// From
// src/GUI/0x007379C0_GUI_GUICharGen_RegisterHandler_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x007379C0
void GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage()
{
    CharGenGenderHandler *h = new CharGenGenderHandler;
    if (!(CharGenSelectGenderMessage::GetType::s_guard & 1))
    {
        CharGenSelectGenderMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectGenderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectGenderMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737A70_GUI_GUICharGen_RegisterHandler_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00737A70
void GUI::GUICharGen::RegisterHandler_CharGenSelectRaceMessage()
{
    CharGenRaceHandler *h = new CharGenRaceHandler;
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectRaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectRaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectRaceMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737B20_GUI_GUICharGen_RegisterHandler_CharGenSelectClassMessage.cpp
// FUNCTION: 0x00737B20
void GUI::GUICharGen::RegisterHandler_CharGenSelectClassMessage()
{
    CharGenClassHandler *h = new CharGenClassHandler;
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectClassMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectClassMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737BD0_GUI_GUICharGen_RegisterHandler_CharGenSelectSpecializationMessage.cpp
// FUNCTION: 0x00737BD0
void GUI::GUICharGen::RegisterHandler_CharGenSelectSpecializationMessage()
{
    CharGenSpecHandler *h = new CharGenSpecHandler;
    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectSpecializationMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectSpecializationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectSpecializationMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737C80_GUI_GUICharGen_RegisterHandler_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00737C80
void GUI::GUICharGen::RegisterHandler_CharGenSelectBackgroundMessage()
{
    CharGenBgHandler *h = new CharGenBgHandler;
    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectBackgroundMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectBackgroundMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&GUICharGen::s_classInfo,
                                                        &CharGenSelectBackgroundMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737D30_GUI_GUICharGen_RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage.cpp
// FUNCTION: 0x00737D30
void GUI::GUICharGen::RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage()
{
    CharGenAppearanceAndSoundHandler *h = new CharGenAppearanceAndSoundHandler;
    if ((CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectAppearanceAndSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo,
                                                        &CharGenSelectAppearanceAndSoundSetMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737DE0_GUI_GUICharGen_RegisterHandler_CharGenSelectNameMessage.cpp
// FUNCTION: 0x00737DE0
void GUI::GUICharGen::RegisterHandler_CharGenSelectNameMessage()
{
    CharGenNameHandler *h = new CharGenNameHandler;
    if (!(CharGenSelectNameMessage::GetType::s_guard & 1))
    {
        CharGenSelectNameMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectNameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenSelectNameMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737E90_GUI_GUICharGen_RegisterHandler_CharGenUpdateBeardMessage.cpp
// FUNCTION: 0x00737E90
void GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage()
{
    CharGenBeardHandler *h = new CharGenBeardHandler;
    if (!(CharGenUpdateBeardMessage::GetType::s_guard & 1))
    {
        CharGenUpdateBeardMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUpdateBeardMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenUpdateBeardMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737F40_GUI_GUICharGen_RegisterHandler_CharGenUploadInfoMessage.cpp
// FUNCTION: 0x00737F40
void GUI::GUICharGen::RegisterHandler_CharGenUploadInfoMessage()
{
    CharGenUploadHandler *h = new CharGenUploadHandler;
    if ((CharGenUploadInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUploadInfoMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUploadInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenUploadInfoMessage::s_classInfo, h);
}

// From
// src/GUI/0x00737FF0_GUI_GUICharGen_RegisterHandler_CharGenSaveInfoMessage.cpp
// FUNCTION: 0x00737FF0
void GUI::GUICharGen::RegisterHandler_CharGenSaveInfoMessage()
{
    CharGenSaveHandler *h = new CharGenSaveHandler;
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSaveInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenSaveInfoMessage::s_classInfo, h);
}

// FUNCTION: 0x007380A0
template <>
void *SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Create(GUI::GUIPaperdoll *object,
                                                                                            void *function, int adjust)
{
    SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll> *p =
        (SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll> *)::operator new(0x10);
    if (p != 0)
    {
        p->SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::MemberGetterFunctor(
            object, function, adjust);
        return p;
    }
    return 0;
}

// FUNCTION: 0x007380D0
template <>
void *SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Create(void *object,
                                                                                            void *function, int adjust)
{
    typedef SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll> T;
    T *p = (T *)::operator new(0x10);
    if (p != 0)
    {
        new (p) T(object, function, adjust);
        return p;
    }
    return 0;
}

// FUNCTION: 0x007381D0
GUI::AppearanceSliderGroup::AppearanceSliderGroup(void *name) : attr58(*static_cast<LocString *>(name)), sub(true)
{
    RegisterMember(this, L"Name", &attr58);
    RegisterMember(this, L"Enabled", &sub);
}

// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup()
{
}

// From
// src/GUI/0x00738410_GUI_GUICharGen_HandleMessage_CharGenResetCreatureMessage.cpp
// FUNCTION: 0x00738410
bool GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage(void *msg)
{
    ClearToken(L"CharGenCreature");
    SmartData::SmartObject *object = 0;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        player->ResetForCharGen();
    }
    CCParty *party = player->party;
    CClientExoApp *app = g_clientExoApp;
    unsigned int id = party->GetHero();
    CCCreature *hero = app->GetCreatureById(id);
    field0xC0 = hero->CGameObject_data.Get();
    paperdoll110->Refresh(hero, true, true);
    if (hero != 0)
    {
        object = hero;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}

// From
// src/GUI/0x00738550_GUI_GUICharGen_HandleMessage_UpdateHeroAppearanceMessage.cpp
// FUNCTION: 0x00738550
bool GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage(int *msg)
{
    ClearToken(L"CharGenCreature");
    SaveLoadProxy *slp = g_clientExoApp->saveLoadProxy;
    const UpdateHeroAppearanceMessage &message = *reinterpret_cast<const UpdateHeroAppearanceMessage *>(msg);
    if (!slp->ImportHeroFromSave(message.heroIndex, message.saveIndex, true, message.refreshSaveList == 1))
    {
        return false;
    }
    CClientExoApp *app = g_clientExoApp;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *hero = app->GetCreatureById(party->GetHero());
    paperdoll110->Refresh(hero, false, true);
    SmartData::SmartObject *object = 0;
    if (hero != 0)
    {
        object = hero;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}

// From src/GUI/0x007386B0_GUI_GUICharGen_HandleMessage_ImportHeroMessage.cpp
// FUNCTION: 0x007386B0
bool GUI::GUICharGen::HandleMessage_ImportHeroMessage(const ImportHeroMessage &msg)
{
    {
        ECBase::ECString key(L"CharGenCreature");
        SmartData::TokenManager *manager = SmartData::TokenManager::Get();
        manager->ClearObject(manager->tokens.GetMemberId((void *)&key));
    }
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    if (!proxy->ImportHeroFromSave(msg.heroIndex, msg.saveIndex, false, true))
    {
        return false;
    }

    CClientExoApp *app = g_clientExoApp;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *hero = app->GetCreatureById(party->GetHero());
    if (!hero)
    {
        return false;
    }
    if (paperdoll110)
    {
        paperdoll110->Refresh(hero, false, true);
    }
    {
        ECBase::ECString key(L"CharGenCreature");
        SmartData::TokenManager::Get()->RegisterToken(key, hero);
    }
    if (EclipseGame::Get())
    {
        ECBase::ECString name(*hero->nameAttribute.GetValueAddress()->GetText());
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'PIMP', &name, 0);
    }
    if (g_clientExoApp->gameModeController->GetGameMode() == 11)
    {
        hero->modelBuildAllowed = true;
    }
    return true;
}

__forceinline unsigned int SliderArraySize(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *arr)
{
    // Keep the loop's count distinct from the checked vector subscript below.
    typedef GUI::AppearanceSlider<float> **Position;
    struct Range
    {
        Position first;
        Position last;
    };
    const Position *__restrict first = &arr->RawFirstRef();
    const Position *__restrict last = &arr->RawLastRef();
    Range range;
    range.first = *first;
    if (!range.first)
    {
        return 0;
    }
    range.last = *last;
    return static_cast<unsigned int>(range.last - range.first);
}

__forceinline GUI::AppearanceSlider<float> **SliderAt(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *arr,
                                                      unsigned i)
{
    if (i < arr->size())
    {
        return &arr->ElementAt(i);
    }
    return &ECBase::ECDynArray<GUI::AppearanceSlider<float> *>::s_default;
}

__forceinline void RefreshSliderAttr(SmartData::IAttribute *a)
{
    a->NotifyObservers();
}

// From src/GUI/0x00738860_GUI_GUICharGen_OnPaperdollChanged.cpp
// FUNCTION: 0x00738860 GUI::GUICharGen::_purecall
void GUI::GUICharGen::_purecall()
{
    unsigned i = 0;
    ECBase::ECDynArray<AppearanceSlider<float> *> *arr = attr134.GetValueAddress();
    for (; i < SliderArraySize(arr); ++i)
    {
        RefreshSliderAttr(&(*SliderAt(arr, i))->attr9c);
    }
}

template <> inline CharGenResetHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage);
}

template <> inline UpdateHeroAppearanceHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage);
}

template <> inline ImportHeroHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICharGen::HandleMessage_ImportHeroMessage);
}

// From
// src/GUI/0x007388C0_GUI_GUICharGen_RegisterHandler_CharGenResetCreatureMessage.cpp
// FUNCTION: 0x007388C0
void GUI::GUICharGen::RegisterHandler_CharGenResetCreatureMessage()
{
    CharGenResetHandler *h = new CharGenResetHandler;
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenResetCreatureMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)->Register(&GUICharGen::s_classInfo, &CharGenResetCreatureMessage::s_classInfo, h);
}

// From
// src/GUI/0x00738970_GUI_GUICharGen_RegisterHandler_UpdateHeroAppearanceMessage.cpp
// FUNCTION: 0x00738970
void GUI::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    UpdateHeroAppearanceHandler *h = new UpdateHeroAppearanceHandler;
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &UpdateHeroAppearanceMessage::s_classInfo, h);
}

// From src/GUI/0x00738A20_GUI_GUICharGen_RegisterHandler_ImportHeroMessage.cpp
// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    ImportHeroHandler *h = new ImportHeroHandler;
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &ImportHeroMessage::s_classInfo, h);
}

template <> inline __declspec(noinline) ECBase::ECDynArray<GUI::AppearanceSliderGroup *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<GUI::AppearanceSlider<float> *>::~ECDynArray()
{
}

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::AppearanceSliderGroup *> &initialValue)
    : value(initialValue)
{
}

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::AppearanceSlider<float> *> &initialValue)
    : value(initialValue)
{
}

// FUNCTION: 0x00738C10 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x00738CA0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetMemberName
// FUNCTION: 0x00738D20 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x00738D40 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x00738D70 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetValue
// FUNCTION: 0x00738EA0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x00738F20 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetMemberName
// FUNCTION: 0x00738FA0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x00738FC0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x00738FF0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetValue
// FUNCTION: 0x007395C0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x00739640 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/GUI/0x00739730_GUI_GUICharGen_GUICharGen.cpp
// FUNCTION: 0x00739730
GUI::GUICharGen::~GUICharGen()
{
    if (paperdoll110 != 0)
    {
        paperdoll110->UnregisterToken();
        delete paperdoll110;
    }
    if (beardSliderObserver != 0)
    {
        delete beardSliderObserver;
    }
    attr134.GetValueAddress()->DestroyAll(0);
}

// From src/GUI/0x00739890_GUI_GUICharGen_GetClassInfo.cpp
// FUNCTION: 0x00739890 GUI::GUICharGen::GetClassInfo
// FUNCTION: 0x007398D0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x00739950 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/GUI/0x007399D0_GUI_GUICharGen_GUICharGen.cpp
// FUNCTION: 0x007399D0
GUI::GUICharGen::GUICharGen(const GUICharGen &other)
    : GUICharGenBase(other), IPaperdollLister(), attrC8(other.attrC8), attrD8(other.attrD8), attrE8(other.attrE8),
      paperdoll110(other.paperdoll110), beardSliderIndex(other.beardSliderIndex), attr118(other.attr118),
      attr134(other.attr134), beardSliderObserver(other.beardSliderObserver)
{
}

typedef GUI::GUIPaperdoll::SliderEntry AppearanceSliderEntry;

template __declspec(noinline) std::vector<GUI::AppearanceSlider<float> *>::iterator std::vector<
    GUI::AppearanceSlider<float> *>::insert(iterator, GUI::AppearanceSlider<float> *const &);

namespace GUI
{
namespace AddAppearanceSlider
{
// 0x00C36BB8 is ECBase::ECDynArray<GUIPaperdoll::SliderEntry>::s_default (a COMDAT static
// template member, so GUICharGen.obj has Pn=0 and emits 0 zero slots in .CRT$XCU); selectany
// preserves its COMDAT linkage while keeping the DAOAddressLibrary name s_defaultSliderEntry.
__declspec(selectany) GUIPaperdoll::SliderEntry s_defaultSliderEntry;

} // namespace AddAppearanceSlider

} // namespace GUI

typedef ECBase::ECDynArray<GUI::AppearanceSlider<float> *> AppearanceSliders;

// VC8 represents these member pointers as a code pointer and a this adjustment.
struct PaperdollMemberFunction
{
    void *function;
    int adjustment;
};

struct SliderIterSlot
{
    void *ptr;
};

__forceinline void *__cdecl operator new(size_t, SliderIterSlot slot) throw()
{
    return slot.ptr;
}

static __forceinline AppearanceSliders *ConfigureAndAppendSlider(
    SmartData::Attribute<AppearanceSliders, SmartData::IndexedPointerMemberLookup> &sliders,
    GUI::AppearanceSlider<float> *slider, GUI::GUIPaperdoll *paper, void *setFn, int setAdjust,
    const PaperdollMemberFunction &getter)
{
    GUI::AppearanceSlider<float> *value = slider;
    PaperdollMemberFunction temporary;
    temporary.adjustment = setAdjust;
    slider->attr9c.getter = static_cast<SmartData::CustomPolicyHelpers::GetterFunctor<float> *>(
        SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Create(paper, getter.function,
                                                                                              getter.adjustment));
    slider->attr9c.setter = static_cast<SmartData::CustomPolicyHelpers::SetterFunctor<float> *>(
        SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Create(
            paper, setFn, static_cast<const volatile PaperdollMemberFunction &>(temporary).adjustment));

    AppearanceSliders *arr = sliders.GetValueAddress();
    if (arr->InlineSize() < arr->capacity())
    {
        GUI::AppearanceSlider<float> **end = arr->RawLast();
        *end = slider;
        arr->RawLastRef() = end + 1;
    }
    else
    {
        GUI::AppearanceSlider<float> **where = arr->RawLast();
        if (arr->RawFirst() > where)
            _invalid_parameter_noinfo();
        AppearanceSliders::iterator end;
        end._Mycont = arr;
        end._Myptr = where;
        // VC8 passes an explicit return buffer for the iterator. Reuse the setter's
        // storage after both callbacks have been bound.
        typedef std::vector<GUI::AppearanceSlider<float> *> SliderVector;
        typedef char IteratorFitsInSetterStorage[sizeof(SliderVector::iterator) == sizeof(temporary) ? 1 : -1];
        SliderIterSlot slot = {&temporary};
        ::new (slot) SliderVector::iterator(arr->insert(end, value));
    }
    return arr;
}

namespace
{
template <class T> struct PointerArrayAccess
{
    static __forceinline void *Get(T *v, unsigned int i)
    {
        return SmartData::IndexedPointerObjectTraits<T>::GetAt(v, i);
    }
};

template <class E> struct PointerArrayAccess<ECBase::ECDynArray<E> >
{
    static __forceinline void *Get(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return (void *)0;
    }
};
} // namespace

template <class A> void *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

template <class T> void *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

// FUNCTION: 0x00739B10
void GUI::GUICharGen::AddAppearanceSlider(int sliderId, int group, void *sliderDefs)
{
    unsigned i = 0;
    ECBase::ECDynArray<AppearanceSliderEntry> *defs =
        static_cast<ECBase::ECDynArray<AppearanceSliderEntry> *>(sliderDefs);
    unsigned count;
    __pragma(inline_depth(0)) count = defs->size();
    __pragma(inline_depth(255)) if (i < count)
    {
        unsigned offset = 0;
        do
        {
            AppearanceSliderEntry *entry;
            if (defs->RawFirst() == 0 || i >= defs->InlineSize())
            {
                entry = &GUI::AddAppearanceSlider::s_defaultSliderEntry;
            }
            else
            {
                entry = static_cast<AppearanceSliderEntry *volatile &>(defs->RawFirstRef()) + offset;
            }
            if (entry->id == sliderId)
            {
                AppearanceSliderEntry *selected;
                if (defs->RawFirst() == 0 || i >= defs->InlineSize())
                {
                    selected = &GUI::AddAppearanceSlider::s_defaultSliderEntry;
                }
                else
                {
                    _ReadWriteBarrier();
                    selected = defs->RawFirstRef() + i;
                }
                if (selected == 0)
                    break;
                AppearanceSlider<float> *slider = new AppearanceSlider<float>(
                    group, static_cast<const TlkString *>(&selected->text), (paperdoll110->*selected->getter)(),
                    selected->isInteger, selected->rangeMin, selected->rangeMax);
                const PaperdollMemberFunction &setter =
                    reinterpret_cast<const PaperdollMemberFunction &>(selected->setter);
                AppearanceSliders *arr =
                    ConfigureAndAppendSlider(attr134, slider, paperdoll110, setter.function, setter.adjustment,
                                             reinterpret_cast<const PaperdollMemberFunction &>(selected->getter));
                if (sliderId == 0x2a)
                {
                    int count = arr->InlineSize();
                    beardSliderIndex = count - 1;
                }
                break;
            }
            ++i;
            ++offset;
            __pragma(inline_depth(0)) count = defs->size();
            __pragma(inline_depth(255))
        } while (i < count);
    }
}

// From
// src/GUI/0x0073A560_GUI_GUICharGen_RegisterHandler_CharGenStartAppearanceSceneMessage.cpp
// FUNCTION: 0x00739D20
bool GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage(int *msg)
{
    const CharGenStartAppearanceSceneMessage &message =
        *reinterpret_cast<const CharGenStartAppearanceSceneMessage *>(msg);
    attr134.GetValueAddress()->DestroyAll(0);
    ECBase::ECDynArray<AppearanceSliderGroup *> *groups = attr118.GetValueAddress();
    AppearanceSliderGroup **slot = &(*groups)[5];
    (*slot)->sub.Set(true);
    slot = &(*groups)[6];
    (*slot)->sub.Set(true);

    GUIPaperdoll *pd = paperdoll110;
    beardSliderIndex = -1;
    if (pd != 0 && pd->paperCreature.Get() != 0)
    {
        if (pd->sourceCreature != 0)
        {
            pd->sourceCreature->modelBuildAllowed = 0;
            Graphics::IBaseObject *model =
                static_cast<Graphics::IBaseObject *>(paperdoll110->sourceCreature->CCObject::GetCurrentModel());
            model->ClearMorph();
            CCCreature *creature = paperdoll110->sourceCreature;
            creature->appearance->ResetHead();
            paperdoll110->ClearPlayerCharMorph();
            if (message.initializeDefaultAppearance == 1)
            {
                if (message.skipDefaultAppearance == 0)
                    paperdoll110->LoadHeadPreset(0.0f, false, false);
                C2DASource *table = g_rules->gdaStore->FindTable(7);
                if (table != 0 && message.skipDefaultAppearance == 0)
                {
                    int row = 1;
                    int rowCount = table->vf14();
                    ECBase::ECString name;
                    for (int i = 0; i < rowCount; ++i)
                    {
                        table->GetStringByRowIndex(i, 0xb49ca166, &name);
                        if (name.EqualsNoCase(ECBase::ECString("default")))
                        {
                            row = i;
                            break;
                        }
                    }
                    float f58 = 0, f64 = 0, f5c = 0, f54 = 0, f68 = 0;
                    int iv70 = 0;
                    float f6c = 0;
                    table->GetFloatByRowIndex(row, 0x5b84aec7, &f58);
                    table->GetFloatByRowIndex(row, 0x97a92b07, &f64);
                    table->GetFloatByRowIndex(row, 0xefbefd6c, &f5c);
                    table->GetFloatByRowIndex(row, 0xdb253899, &f54);
                    table->GetFloatByRowIndex(row, 0x3a4bfc34, &f68);
                    table->GetIntByRowIndex(row, 0xc9210008, &iv70);
                    table->GetFloatByRowIndex(row, 0x39950924, &f6c);
                    CCCreature *obj = paperdoll110->paperCreature.Get();
                    if (obj)
                    {
                        PortraitProperties **data = obj->portraitProperties.GetValueAddress();
                        (*data)->f58 = f58;
                        (*data)->f5c = f64;
                        (*data)->f60 = f5c;
                        (*data)->f64 = f68;
                        (*data)->f68 = f54;
                        (*data)->portraitTint.Set((float)iv70);
                        (*data)->expressionTime = f6c;
                    }
                }
            }
        }
        paperdoll110->UpdateCharGenScreenshot();
        paperdoll110->paperCreature.Get()->SetIsPlayerCharacter(1);
        paperdoll110->paperCreature.Get()->UpdatePortrait();
        ECBase::ECDynArray<GUIPaperdoll::SliderEntry> entries(0);
        paperdoll110->BuildSliderEntries(&entries);
        AddAppearanceSlider(40, 0, &entries);
        AddAppearanceSlider(44, 1, &entries);
        AddAppearanceSlider(45, 1, &entries);
        AddAppearanceSlider(46, 1, &entries);
        AddAppearanceSlider(47, 1, &entries);
        AddAppearanceSlider(48, 1, &entries);
        AddAppearanceSlider(49, 1, &entries);
        AddAppearanceSlider(8, 1, &entries);
        AddAppearanceSlider(9, 1, &entries);
        AddAppearanceSlider(34, 1, &entries);
        AddAppearanceSlider(35, 1, &entries);
        AddAppearanceSlider(36, 1, &entries);
        AddAppearanceSlider(41, 2, &entries);
        AddAppearanceSlider(42, 2, &entries);
        AddAppearanceSlider(43, 2, &entries);
        AddAppearanceSlider(37, 2, &entries);
        AddAppearanceSlider(38, 2, &entries);
        AddAppearanceSlider(39, 2, &entries);
        AddAppearanceSlider(10, 3, &entries);
        AddAppearanceSlider(6, 3, &entries);
        AddAppearanceSlider(4, 3, &entries);
        AddAppearanceSlider(5, 3, &entries);
        AddAppearanceSlider(7, 3, &entries);
        AddAppearanceSlider(16, 3, &entries);
        AddAppearanceSlider(17, 3, &entries);
        AddAppearanceSlider(30, 4, &entries);
        AddAppearanceSlider(27, 4, &entries);
        AddAppearanceSlider(25, 4, &entries);
        AddAppearanceSlider(24, 4, &entries);
        AddAppearanceSlider(29, 4, &entries);
        AddAppearanceSlider(22, 4, &entries);
        AddAppearanceSlider(23, 4, &entries);
        AddAppearanceSlider(26, 4, &entries);
        AddAppearanceSlider(28, 4, &entries);
        AddAppearanceSlider(0, 5, &entries);
        AddAppearanceSlider(1, 5, &entries);
        AddAppearanceSlider(2, 5, &entries);
        AddAppearanceSlider(3, 5, &entries);
        AddAppearanceSlider(11, 6, &entries);
        AddAppearanceSlider(15, 6, &entries);
        AddAppearanceSlider(12, 6, &entries);
        AddAppearanceSlider(13, 6, &entries);
        AddAppearanceSlider(14, 6, &entries);
        AddAppearanceSlider(18, 6, &entries);
        AddAppearanceSlider(19, 6, &entries);
        AddAppearanceSlider(20, 6, &entries);
        AddAppearanceSlider(21, 6, &entries);
        AddAppearanceSlider(31, 7, &entries);
        AddAppearanceSlider(32, 7, &entries);
        AddAppearanceSlider(33, 7, &entries);
        AddAppearanceSlider(50, 8, &entries);
        AddAppearanceSlider(51, 8, &entries);
        AddAppearanceSlider(52, 8, &entries);
        AddAppearanceSlider(53, 8, &entries);
        AddAppearanceSlider(54, 8, &entries);
        AddAppearanceSlider(55, 8, &entries);
        AddAppearanceSlider(56, 8, &entries);
        AddAppearanceSlider(57, 8, &entries);
        if (!beardSliderObserver && beardSliderIndex >= 0)
        {
            ECBase::ECString path(L"GUICharGen.AppearanceSliders.");
            path.append(static_cast<long>(beardSliderIndex));
            path.append(L".Value");
            beardSliderObserver = new SmartData::TokenStringNotifier(&path, new CharGenUpdateBeardMessage, this);
            beardSliderObserver->Refresh();
        }
    }
    return true;
}

template <> inline CharGenStartAppearanceHandler::MemberFunctionMessageHandler()
{
    bool (GUI::GUICharGen::*cb)(int *) = &GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage;
    memcpy(&handlerFn, &cb, sizeof(cb));
}

// FUNCTION: 0x0073A560
void GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage()
{
    CharGenStartAppearanceHandler *h = new CharGenStartAppearanceHandler;
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartAppearanceSceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenStartAppearanceSceneMessage::s_classInfo,
                                                        h);
}

// From src/GUI/0x0073A610_GUI_GUICharGen_Clone.cpp
// FUNCTION: 0x0073A610
SmartData::SmartObject *GUI::GUICharGen::Clone()
{
    return new GUICharGen(*this);
}

// FUNCTION: 0x0073A6A0 MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>

// FUNCTION: 0x0073A760 MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>

// FUNCTION: 0x0073A820 MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>

// FUNCTION: 0x0073A8E0 MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>

// FUNCTION: 0x0073A9A0 MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>

// FUNCTION: 0x0073AA60 MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>

// FUNCTION: 0x0073AB20 MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>

// FUNCTION: 0x0073ABE0 MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>

// FUNCTION: 0x0073ACA0 MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>

// FUNCTION: 0x0073AD60 MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>

// FUNCTION: 0x0073AE20 MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>

// FUNCTION: 0x0073AEE0 MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>

extern ECBase::ECString g_emptyString;
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value);

namespace SmartData
{
// FUNCTION: 0x0073AFA0
void ConvertBoolFromString(void *text, unsigned char *out)
{
    std::wstringstream stream;
    static_cast<const ECBase::ECString *>(text)->WriteTo(stream);
    FUN_004D29F0(stream, *out);
}

// FUNCTION: 0x0073B050
void __cdecl ConvertBoolToString(const unsigned char *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << (long)*value;
    outString->Assign(ss.str().c_str());
}
} // namespace SmartData

// From src/GUI/0x0073B140_GUI_GUICharGen_RegisterMessageHandlers.cpp
// FUNCTION: 0x0073B140
void GUI::GUICharGen::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUICharGen *self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenResetCreatureMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectGenderMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectRaceMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectClassMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectSpecializationMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectBackgroundMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartAppearanceSceneMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectNameMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_UpdateHeroAppearanceMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_ImportHeroMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenUpdateBeardMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenUploadInfoMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSaveInfoMessage();
}

// FUNCTION: 0x0073B200
template <>
inline void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>::SetFromText(void *text)
{
    unsigned char val = Get();
    SmartData::ConvertBoolFromString(text, &val);
    Set(val);
}

// FUNCTION: 0x0073B240
template <>
inline void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetTextInto(void *out)
{
    unsigned char val = Get();
    SmartData::ConvertBoolToString(&val, static_cast<ECBase::ECString *>(out));
    return out;
}

// FUNCTION: 0x0073B270
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned char value = Get();
    SmartData::ConvertBoolToString(&value, &text);
    return text;
}

// FUNCTION: 0x0073B300
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text)
{
    float value = Get();
    String::ToFloat(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x0073B340
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out)
{
    float v = Get();
    String::FromFloat(&v, static_cast<ECBase::ECString *>(out));
    return out;
}

// FUNCTION: 0x0073B370
template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    char buffer[8];
    *buffer = 0;
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

// From src/GUI/0x0073B400_GUI_GUICharGen_RegisterClass.cpp
// FUNCTION: 0x0073B400
void GUI::GUICharGen::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        GUICharGenBase::RegisterClass();
        GUICharGen::RegisterMessageHandlers();
    }
}

static __forceinline void AppendSliderGroup(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> &groups,
                                            GUI::AppearanceSliderGroup *group)
{
    groups.push_back(group);
}

static __forceinline const ECBase::ECString &CharGenSceneName(const ECBase::ECString &name)
{
    return name;
}

static __forceinline const LocString *SliderGroupName(const LocString &name)
{
    return &name;
}

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
    : GUICharGenBase(CharGenSceneName(L"CharGen"), 0), attrC8(false), attrD8(false), attrE8(ECBase::ECString()),
      paperdoll110(0), beardSliderIndex(-1), attr118(ECBase::ECDynArray<AppearanceSliderGroup *>(0)),
      attr134(ECBase::ECDynArray<AppearanceSlider<float> *>(0)), beardSliderObserver(0)
{
    RegisterTokenObject(L"GUICharGen", this);
    AddNamedMember(L"ImportEnabled", &attrC8);
    AddNamedMember(L"CharCreatorRunning", &attrD8);
    AddNamedMember(L"AppearanceSliderGroups", &attr118);
    AddNamedMember(L"AppearanceSliders", &attr134);
    AddNamedMember(L"TempCharName", &attrE8);
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7a3)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7a4)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7b0)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7b8)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7c1)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7cb)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7d0)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7da)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7de)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7e6)))));

    MessageFactoryRegistry::Get()->RegisterText<CharGenResetCreatureMessage>(L"CharGenResetCreatureMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectGenderMessage>(L"CharGenSelectGenderMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectRaceMessage>(L"CharGenSelectRaceMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectClassMessage>(L"CharGenSelectClassMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectSpecializationMessage>(
        L"CharGenSelectSpecializationMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectBackgroundMessage>(L"CharGenSelectBackgroundMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenStartAppearanceSceneMessage>(
        L"CharGenStartAppearanceSceneMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(
        L"CharGenSelectAppearanceAndSoundSetMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectNameMessage>(L"CharGenSelectNameMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenUpdateBeardMessage>(L"CharGenUpdateBeardMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenUploadInfoMessage>(L"CharGenUploadInfoMessage");
    MessageFactoryRegistry::Get()->RegisterText<CharGenSaveInfoMessage>(L"CharGenSaveInfoMessage");
}

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    getter->Call();
    return 0;
}

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    getter->Call();
    return 0;
}

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData
