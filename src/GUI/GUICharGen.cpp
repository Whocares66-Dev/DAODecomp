// The original translation unit of the object 0x00734360..0x0073BF30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "SmartData/Attribute.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GUI/GUIPaperdoll.h"
#include "GUIPaperdollScene.h"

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
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
#include "CharGenUpdateBeardMessage.h"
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
#include "SmartData/IndexedPointerArrayTraits.h"

Messages::ClassInfo CharGenUpdateBeardMessage::s_classInfo = {-1, 0};

extern CRules *g_rules;

// Keep the separate GetValueAddress calls in HandleMessage(CharGenSelectNameMessage).
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();

template <> SmartData::Attribute<TlkString>::Attribute(const LocString &);
template <> SmartData::Attribute<TlkString>::~Attribute();
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::Attribute(const float &) throw();
template <> SmartData::Attribute<float>::Attribute(const float &);
template <> SmartData::Attribute<float>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString>::Attribute(const SmartData::Attribute<ECBase::ECString> &);

Messages::ClassInfo GUI::GUICharGen::s_classInfo = {-1, 0};

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

inline void SetSliderGroupEnabled(GUI::AppearanceSliderGroup *group, bool enabled)
{
    SmartData::Attribute<bool> *sub = &group->sub;
    sub->Set(enabled);
    sub->NotifyObservers();
}

Messages::ClassInfo CharGenResetCreatureMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectGenderMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectRaceMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectClassMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectSpecializationMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectBackgroundMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenStartAppearanceSceneMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectAppearanceAndSoundSetMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSelectNameMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenUploadInfoMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CharGenSaveInfoMessage::s_classInfo = {-1, 0};

// FUNCTION: 0x00734360
inline GUI::IPaperdollLister::~IPaperdollLister()
{
}

// FUNCTION: 0x00734390
bool GUI::GUICharGen::HandleMessage(const ::CharGenUploadInfoMessage &message)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->UpdateCharacterPortrait();
        Online::UploadCharacterInfo(false);
        return true;
    }
    return false;
}

// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->Update(dt);
    }
}

// FUNCTION: 0x007343E0
Messages::ClassInfo *UpdateHeroAppearanceMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734420
Messages::ClassInfo *ImportHeroMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734460
Messages::ClassInfo *CharGenUpdateBeardMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x007344A0 CharGenUpdateBeardMessage::CharGenUpdateBeardMessage

// FUNCTION: 0x007344C0
void CharGenUpdateBeardMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734520
void CharGenUpdateBeardMessage::Read(Messages::DataStream *stream)
{
    stream->ReadFloat(&beardValue);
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

// FUNCTION: 0x007346E0
Messages::ClassInfo *CharGenResetCreatureMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734720
void CharGenResetCreatureMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734780
ECBase::ECString *CharGenResetCreatureMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenResetCreatureMessage");
    return &s_name;
}

// FUNCTION: 0x007347F0
inline CharGenSelectGenderMessage::CharGenSelectGenderMessage()
{
    creatureId = 0;
    previousGenderId = 0;
    genderId = 0;
    rebuildPaperdoll = 0;
}

// FUNCTION: 0x00734810
Messages::ClassInfo *CharGenSelectGenderMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734850
void CharGenSelectGenderMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x007348B0
ECBase::ECString *CharGenSelectGenderMessage::GetName()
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
void CharGenSelectGenderMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousGenderId);
    input->ReadUInt32(&genderId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// FUNCTION: 0x00734920
inline CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    creatureId = 0;
    previousRaceId = 0;
    raceId = 0;
    rebuildPaperdoll = 0;
}

// FUNCTION: 0x00734940
Messages::ClassInfo *CharGenSelectRaceMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734980
void CharGenSelectRaceMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x007349E0
ECBase::ECString *CharGenSelectRaceMessage::GetName()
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
void CharGenSelectRaceMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousRaceId);
    input->ReadUInt32(&raceId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// FUNCTION: 0x00734A50
inline CharGenSelectClassMessage::CharGenSelectClassMessage()
    : creatureId(0), previousClassId(0), classId(0), rebuildPaperdoll(0)
{
}

// FUNCTION: 0x00734A70
Messages::ClassInfo *CharGenSelectClassMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734AB0
void CharGenSelectClassMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734B10
ECBase::ECString *CharGenSelectClassMessage::GetName()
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
void CharGenSelectClassMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousClassId);
    input->ReadUInt32(&classId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// FUNCTION: 0x00734B80
Messages::ClassInfo *CharGenSelectSpecializationMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734BC0
void CharGenSelectSpecializationMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734C20
ECBase::ECString *CharGenSelectSpecializationMessage::GetName()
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
void CharGenSelectSpecializationMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&specializationId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// FUNCTION: 0x00734C90
inline CharGenSelectBackgroundMessage::CharGenSelectBackgroundMessage()
{
    creatureId = 0;
    previousBackgroundId = 0;
    backgroundId = 0;
    rebuildPaperdoll = 0;
}

// FUNCTION: 0x00734CB0
Messages::ClassInfo *CharGenSelectBackgroundMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734CF0
void CharGenSelectBackgroundMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734D50
void CharGenSelectBackgroundMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousBackgroundId);
    input->ReadUInt32(&backgroundId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// FUNCTION: 0x00734DA0
ECBase::ECString *CharGenSelectBackgroundMessage::GetName()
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

// FUNCTION: 0x00734E10
Messages::ClassInfo *CharGenStartAppearanceSceneMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734E50
void CharGenStartAppearanceSceneMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00734EB0
ECBase::ECString *CharGenStartAppearanceSceneMessage::GetName()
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
void CharGenStartAppearanceSceneMessage::Read(Messages::DataStream *input)
{
    input->ReadUInt32(&initializeDefaultAppearance);
    input->ReadUInt32(&skipDefaultAppearance);
}

// FUNCTION: 0x00734F20
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage()
    : Messages::GameMessage(), creatureId(0), appearanceId(0)
{
}

// FUNCTION: 0x00734F80
Messages::ClassInfo *CharGenSelectAppearanceAndSoundSetMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00734FC0
void CharGenSelectAppearanceAndSoundSetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00735020
void CharGenSelectAppearanceAndSoundSetMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&this->creatureId);
    stream->ReadUInt32(&this->appearanceId);
    stream->ReadString(&this->name);
}

// FUNCTION: 0x00735060
ECBase::ECString *CharGenSelectAppearanceAndSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectAppearanceAndSoundSetMessage");
    return &s_name;
}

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

// FUNCTION: 0x007351A0
Messages::ClassInfo *CharGenSelectNameMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x007351E0
void CharGenSelectNameMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00735240
ECBase::ECString *CharGenSelectNameMessage::GetName()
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
void CharGenSelectNameMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&creatureId);
}

// FUNCTION: 0x007352B0
Messages::ClassInfo *CharGenUploadInfoMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x007352F0
void CharGenUploadInfoMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00735350
ECBase::ECString *CharGenUploadInfoMessage::GetName()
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

// FUNCTION: 0x007353C0
Messages::ClassInfo *CharGenSaveInfoMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00735400
void CharGenSaveInfoMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00735460
ECBase::ECString *CharGenSaveInfoMessage::GetName()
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
    paperdoll110->lister2d0 = this;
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
    ClearTokenObject(L"CharGenCreature");
    CCCreature *c = g_clientExoApp->GetCreatureById(field0xC0);
    if (c != 0)
    {
        c->UpdatePortrait();
    }
}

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

// FUNCTION: 0x00735740
Messages::Message *CharGenUpdateBeardMessage::Clone()
{
    return new CharGenUpdateBeardMessage(*this);
}

// FUNCTION: 0x007357B0
ECBase::ECString *CharGenUpdateBeardMessage::GetName()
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

// FUNCTION: 0x00735820 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00735860 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007358C0 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x007358E0 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

// FUNCTION: 0x00735900 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute

// FUNCTION: 0x00735990 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::CustomStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007359F0
template <> float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::Get() const throw()
{
    return getter->Call();
}

// FUNCTION: 0x00735A00
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage> *SmartData::Attribute<
    float, SmartData::NoMemberLookup, SmartData::CustomStorage>::Set(float value)
{
    if (getter->Call() != value)
    {
        setter->Call(value);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00735A50
template <> double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x00735A60
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::SetFromAttribute(
    SmartData::IAttribute *other)
{
    int *type = other->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(static_cast<Attribute *>(other)->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735AB0
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::HasMember(unsigned int)
{
    Get();
    return false;
}

// FUNCTION: 0x00735AC0
template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetMemberId(
    const ECBase::ECString *)
{
    Get();
    return 0;
}

// FUNCTION: 0x00735AD0
template <>
ECBase::ECString *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetMemberName(
    unsigned int key)
{
    Get();
    return &g_emptyString;
}

// FUNCTION: 0x00735AE0
template <> int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetMemberCount()
{
    getter->Call();
    return 0;
}

// FUNCTION: 0x00735B30
Messages::Message *CharGenResetCreatureMessage::Create()
{
    return new CharGenResetCreatureMessage();
}

// FUNCTION: 0x00735B90
Messages::Message *CharGenSelectGenderMessage::Create()
{
    return new CharGenSelectGenderMessage();
}

// FUNCTION: 0x00735C10
Messages::Message *CharGenSelectRaceMessage::Create()
{
    return new CharGenSelectRaceMessage();
}

// FUNCTION: 0x00735C90
Messages::Message *CharGenSelectClassMessage::Create()
{
    return new CharGenSelectClassMessage();
}

// FUNCTION: 0x00735D10
Messages::Message *CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}

// FUNCTION: 0x00735D90
Messages::Message *CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage *p = new CharGenSelectBackgroundMessage();
    return p;
}

// FUNCTION: 0x00735E10
Messages::Message *CharGenStartAppearanceSceneMessage::Create(void)
{
    return new CharGenStartAppearanceSceneMessage();
}

// FUNCTION: 0x00735E90
Messages::Message *CharGenSelectAppearanceAndSoundSetMessage::Create()
{
    return new CharGenSelectAppearanceAndSoundSetMessage();
}

// FUNCTION: 0x00735F00
Messages::Message *CharGenSelectNameMessage::Create()
{
    return new CharGenSelectNameMessage();
}

// FUNCTION: 0x00735F80
Messages::Message *CharGenUploadInfoMessage::Create()
{
    return new CharGenUploadInfoMessage();
}

// FUNCTION: 0x00735FE0
Messages::Message *CharGenSaveInfoMessage::Create()
{
    return new CharGenSaveInfoMessage();
}

// FUNCTION: 0x00736040
template <> float SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Call()
{
    return (object->*function)();
}

// FUNCTION: 0x00736050
template <> void SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Call(float value)
{
    (object->*function)(value);
}

// FUNCTION: 0x00736140
Messages::Message *CharGenResetCreatureMessage::Clone()
{
    return new CharGenResetCreatureMessage(*this);
}

// FUNCTION: 0x007361B0
Messages::Message *CharGenSelectGenderMessage::Clone()
{
    return new CharGenSelectGenderMessage(*this);
}

// FUNCTION: 0x00736230
Messages::Message *CharGenSelectRaceMessage::Clone()
{
    return new CharGenSelectRaceMessage(*this);
}

// FUNCTION: 0x007362B0
Messages::Message *CharGenSelectClassMessage::Clone()
{
    return new CharGenSelectClassMessage(*this);
}

// FUNCTION: 0x00736330
Messages::Message *CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}

// FUNCTION: 0x007363B0
Messages::Message *CharGenSelectBackgroundMessage::Clone()
{
    return new CharGenSelectBackgroundMessage(*this);
}

// FUNCTION: 0x00736430
Messages::Message *CharGenStartAppearanceSceneMessage::Clone()
{
    return new CharGenStartAppearanceSceneMessage(*this);
}

// FUNCTION: 0x007364A0
Messages::Message *CharGenSelectAppearanceAndSoundSetMessage::Clone()
{
    return new CharGenSelectAppearanceAndSoundSetMessage(*this);
}

// FUNCTION: 0x00736530
Messages::Message *CharGenSelectNameMessage::Clone()
{
    return new CharGenSelectNameMessage(*this);
}

// FUNCTION: 0x007365A0
Messages::Message *CharGenUploadInfoMessage::Clone()
{
    return new CharGenUploadInfoMessage(*this);
}

// FUNCTION: 0x00736610
Messages::Message *CharGenSaveInfoMessage::Clone()
{
    return new CharGenSaveInfoMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenResetCreatureMessage::Read(Messages::DataStream *)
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

// FUNCTION: 0x00736680
bool GUI::GUICharGen::HandleMessage(const ::CharGenStartMessage &message)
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
    ev->SetObject(0, message.creatureId);
    ev->type = 0x2c;
    ev->SetInteger(0, message.isLevelUp);
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    return true;
}

// FUNCTION: 0x00736760
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectGenderMessage &message)
{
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

// FUNCTION: 0x00736860
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectRaceMessage &message)
{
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

// FUNCTION: 0x007369F0
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectClassMessage &message)
{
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

// FUNCTION: 0x00736B80
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectSpecializationMessage &message)
{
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

// FUNCTION: 0x00736C80
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectBackgroundMessage &message)
{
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

// FUNCTION: 0x00736E10
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectAppearanceAndSoundSetMessage &message)
{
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

// FUNCTION: 0x00736F00
bool GUI::GUICharGen::HandleMessage(const ::CharGenSelectNameMessage &message)
{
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

// FUNCTION: 0x00737050
bool GUI::GUICharGen::HandleMessage(const ::CharGenUpdateBeardMessage &message)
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
            SetSliderGroupEnabled(*g, false);
            g = &(*h2)[6];
            SetSliderGroupEnabled(*g, false);
            return true;
        }
    }
    ECBase::ECDynArray<AppearanceSliderGroup *> *h3 = attr118.GetValueAddress();
    GUI::AppearanceSliderGroup **g3;
    g3 = &(*h3)[5];
    SetSliderGroupEnabled(*g3, true);
    g3 = &(*h3)[6];
    SetSliderGroupEnabled(*g3, true);
    return true;
}

// FUNCTION: 0x007371C0
bool GUI::GUICharGen::HandleMessage(const ::CharGenSaveInfoMessage &message)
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

// FUNCTION: 0x00737460
GUI::AppearanceSlider<float>::AppearanceSlider(unsigned char group, const LocString &name, float value, bool integral,
                                               float min, float max)
    : attr58(group), attr68(name), attr9c(value), attrb0(min), attrc0(max), attrd0(true), attre0(integral)
{
    RegisterNamedMember(this, L"Group", &attr58);
    RegisterNamedMember(this, L"Name", &attr68);
    RegisterNamedMember(this, L"Value", &attr9c);
    RegisterNamedMember(this, L"Min", &attrb0);
    RegisterNamedMember(this, L"Max", &attrc0);
    RegisterNamedMember(this, L"Enabled", &attrd0);
    RegisterNamedMember(this, L"Integral", &attre0);
}

// FUNCTION: 0x00737820
GUI::AppearanceSlider<float>::~AppearanceSlider()
{
}

// FUNCTION: 0x007380A0
template <>
SmartData::CustomPolicyHelpers::GetterFunctor<float> *SmartData::CustomPolicyHelpers::MemberGetterFunctor<
    float, GUI::GUIPaperdoll>::Create(GUI::GUIPaperdoll *object, float (GUI::GUIPaperdoll::*function)())
{
    return new MemberGetterFunctor(object, function);
}

// FUNCTION: 0x007380D0
template <>
SmartData::CustomPolicyHelpers::SetterFunctor<float> *SmartData::CustomPolicyHelpers::MemberSetterFunctor<
    float, GUI::GUIPaperdoll>::Create(GUI::GUIPaperdoll *object, void (GUI::GUIPaperdoll::*function)(float))
{
    return new MemberSetterFunctor(object, function);
}

// FUNCTION: 0x007381D0
GUI::AppearanceSliderGroup::AppearanceSliderGroup(const LocString &name) : attr58(name), sub(true)
{
    RegisterNamedMember(this, L"Name", &attr58);
    RegisterNamedMember(this, L"Enabled", &sub);
}

// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup()
{
}

// FUNCTION: 0x00738410
bool GUI::GUICharGen::HandleMessage(const ::CharGenResetCreatureMessage &message)
{
    ClearTokenObject(L"CharGenCreature");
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
    SmartData::TokenManager::Get()->RegisterToken(L"CharGenCreature", object);
    return true;
}

// FUNCTION: 0x00738550
bool GUI::GUICharGen::HandleMessage(const ::UpdateHeroAppearanceMessage &message)
{
    ClearTokenObject(L"CharGenCreature");
    SaveLoadProxy *slp = g_clientExoApp->saveLoadProxy;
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
    SmartData::TokenManager::Get()->RegisterToken(L"CharGenCreature", object);
    return true;
}

// FUNCTION: 0x007386B0
bool GUI::GUICharGen::HandleMessage(const ::ImportHeroMessage &message)
{
    {
        ECBase::ECString key(L"CharGenCreature");
        SmartData::TokenManager *manager = SmartData::TokenManager::Get();
        manager->ClearObject(manager->tokens.GetMemberId(&key));
    }
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    if (!proxy->ImportHeroFromSave(message.heroIndex, message.saveIndex, false, true))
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

inline void RefreshSliderAttr(SmartData::IAttribute *a)
{
    a->NotifyObservers();
}

// FUNCTION: 0x00738860 GUI::GUICharGen::_purecall
void GUI::GUICharGen::_purecall()
{
    for (unsigned i = 0; i < attr134.GetValueAddress()->size(); ++i)
    {
        RefreshSliderAttr(&(*attr134.GetValueAddress())[i]->attr9c);
    }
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

// FUNCTION: 0x00739890 GUI::GUICharGen::GetClassInfo
// FUNCTION: 0x007398D0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x00739950 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007399D0
GUI::GUICharGen::GUICharGen(const GUICharGen &other)
    : GUICharGenBase(other), IPaperdollLister(), attrC8(other.attrC8), attrD8(other.attrD8), attrE8(other.attrE8),
      paperdoll110(other.paperdoll110), beardSliderIndex(other.beardSliderIndex), attr118(other.attr118),
      attr134(other.attr134), beardSliderObserver(other.beardSliderObserver)
{
}

typedef GUI::GUIPaperdoll::SliderEntry AppearanceSliderEntry;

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

// ECBase::ECDynArray::GetOrDefault with the slider list's default element under the name the address library gives
// it (0x00C36BB8; GetOrDefault itself references ECDynArray<SliderEntry>::s_default, the same address).
static __forceinline AppearanceSliderEntry *SliderEntryAt(ECBase::ECDynArray<AppearanceSliderEntry> *defs, unsigned i)
{
    if (defs->RawFirst() != 0 && i < defs->size())
        return &defs->ElementAt(i);
    return &GUI::AddAppearanceSlider::s_defaultSliderEntry;
}

static __forceinline void BindSliderAccessors(GUI::AppearanceSlider<float> *slider, GUI::GUIPaperdoll *paper,
                                              GUI::GUIPaperdoll::SliderEntry::Setter setter,
                                              const GUI::GUIPaperdoll::SliderEntry::Getter &getter)
{
    slider->attr9c.getter =
        SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Create(paper, getter);
    slider->attr9c.setter =
        SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Create(paper, setter);
}

// FUNCTION: 0x00739B10
void GUI::GUICharGen::AddAppearanceSlider(int sliderId, int group,
                                       ECBase::ECDynArray<AppearanceSliderEntry> *defs)
{
    AppearanceSliderEntry *selected = 0;
    for (unsigned i = 0; i < defs->size(); ++i)
    {
        if (SliderEntryAt(defs, i)->id == sliderId)
        {
            selected = SliderEntryAt(defs, i);
            break;
        }
    }
    if (selected != 0)
    {
        AppearanceSlider<float> *slider =
            new AppearanceSlider<float>(group, selected->text, (paperdoll110->*selected->getter)(), selected->isInteger,
                                        selected->rangeMin, selected->rangeMax);
        BindSliderAccessors(slider, paperdoll110, selected->setter.fn, selected->getter);
        AppearanceSliders *arr = attr134.GetValueAddress();
        arr->push_back(slider);
        if (sliderId == 0x2a)
        {
            int count = arr->InlineSize();
            beardSliderIndex = count - 1;
        }
    }
}

// FUNCTION: 0x00739D20
bool GUI::GUICharGen::HandleMessage(const ::CharGenStartAppearanceSceneMessage &message)
{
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
                paperdoll110->sourceCreature->CCObject::GetCurrentModel();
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
void ConvertBoolFromString(const ECBase::ECString *text, unsigned char *out)
{
    std::wstringstream stream;
    text->WriteTo(stream);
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

// FUNCTION: 0x00737910 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenStartMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x007379C0 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectGenderMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737A70 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectRaceMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737B20 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectClassMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737BD0 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectSpecializationMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737C80 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectBackgroundMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737D30 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectAppearanceAndSoundSetMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737DE0 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSelectNameMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737E90 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenUpdateBeardMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737F40 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenUploadInfoMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00737FF0 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenSaveInfoMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x007388C0 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenResetCreatureMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00738970 MessageRegistry::RegisterHandler<GUI::GUICharGen,UpdateHeroAppearanceMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x00738A20 MessageRegistry::RegisterHandler<GUI::GUICharGen,ImportHeroMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x0073A560 MessageRegistry::RegisterHandler<GUI::GUICharGen,CharGenStartAppearanceSceneMessage,{GUI::GUICharGen::HandleMessage,0}>

// FUNCTION: 0x0073B140
void GUI::GUICharGen::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenResetCreatureMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenStartMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectGenderMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectRaceMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectClassMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectSpecializationMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectBackgroundMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSelectNameMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, ImportHeroMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenUpdateBeardMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenUploadInfoMessage, &GUI::GUICharGen::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUICharGen, CharGenSaveInfoMessage, &GUI::GUICharGen::HandleMessage>();
}

// FUNCTION: 0x0073B200 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x0073B240 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x0073B270 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x0073B300
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::SetFromText(
    const ECBase::ECString *text)
{
    float value = Get();
    String::ToFloat(*text, &value);
    Set(value);
}

// FUNCTION: 0x0073B340
template <>
ECBase::ECString *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetTextInto(
    ECBase::ECString *out)
{
    float v = Get();
    String::FromFloat(&v, out);
    return out;
}

// FUNCTION: 0x0073B370
template <> ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetText()
{
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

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

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
    : GUICharGenBase(L"CharGen", 0), attrC8(false), attrD8(false), attrE8(ECBase::ECString()), paperdoll110(0),
      beardSliderIndex(-1), attr118(ECBase::ECDynArray<AppearanceSliderGroup *>(0)),
      attr134(ECBase::ECDynArray<AppearanceSlider<float> *>(0)), beardSliderObserver(0)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICharGen", this);
    AddNamedMember(L"ImportEnabled", &attrC8);
    AddNamedMember(L"CharCreatorRunning", &attrD8);
    AddNamedMember(L"AppearanceSliderGroups", &attr118);
    AddNamedMember(L"AppearanceSliders", &attr134);
    AddNamedMember(L"TempCharName", &attrE8);
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7a3)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7a4)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7b0)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7b8)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7c1)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7cb)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7d0)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7da)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7de)));
    attr118.GetValueAddress()->push_back(new AppearanceSliderGroup(LocString(0x5b7e6)));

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
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::CreateMemberIterator()
{
    getter->Call();
    return 0;
}

template <> void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::GetOwner()
{
    getter->Call();
    return 0;
}
