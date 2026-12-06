// The original translation unit of the object 0x0072A470..0x0072C210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GUI/GUIDebugOptions.h"
#include "CommitOptionsMessage.h"
#include "CClientOptions.h"
#include "DebugOptions.h"
#include "GuiMovie.h"
#include "GUI/ScaleformManager.h"
#include "gfx/GFxPlayer.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/MemberIterator.h"
#include "TestMessage.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

Messages::ClassInfo GUI::GUIDebugOptions::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, TestMessage,
                                                        &GUI::GUIDebugOptions::HandleMessage>
    TestHandler;

template <> inline TestHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIDebugOptions::HandleMessage);
}

bool GUI::GUIDebugOptions::HandleMessage(const TestMessage &)
{
    return true;
}

#include "GUI/GUIArmyControl.h"

Messages::ClassInfo GUI::GUIArmyControl::s_classInfo = {-1, 0};

#include "GUI/GUIPartyPicker.h"
#include "CCParty.h"
#include "CClientExoApp.h"

namespace GUI
{
Messages::ClassInfo GUIPartyPicker::s_classInfo = {-1, 0};

}

#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUITournamentScoreboard::s_classInfo = {-1, 0};

// FUNCTION: 0x0072A470
void GUI::GUIDebugOptions::Close()
{
    GUIScene::Close();
    CommitOptionsMessage msg;
    g_ClientOptions->HandleMessage_CommitOptionsMessage(msg);
}

// FUNCTION: 0x0072A4E0 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// The float attribute's type tag (the address library files this under another attribute type): the
// address of an .rdata constant. OnShow calls it.
// FUNCTION: 0x0072A510
template <> inline __declspec(noinline) int *SmartData::Attribute<float>::GetTypeTag()
{
    extern const int DAT_00B190A4;
    return const_cast<int *>(&DAT_00B190A4);
}

// FUNCTION: 0x0072A530 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// From src/Data/0x0072A590_SmartData_IAttribute_RemoveMember.cpp
// FUNCTION: 0x0072A590
void SmartData::IAttribute::RemoveMember(unsigned int key)
{
    this->NotifyObservers();
}

// FUNCTION: 0x0072A5C0
void GUI::GUIDebugOptions::OnShow()
{
    GUIScene::OnShow();
    GuiMovie *movie = g_scaleformManager->FindMovie(*filename.GetValueAddress());
    if (movie)
    {
        SmartData::Attribute<bool> attrB(false);
        union {
            int integer;
            float real;
            int *tag;
        } temporary;
        temporary.integer = 0;
        SmartData::Attribute<int> attrI(temporary.integer);
        temporary.real = 0.0f;
        SmartData::Attribute<float> attrF(temporary.real);
        DebugOptions *options = &g_ClientOptions->debugOptions;
        SmartData::MemberIterator it(static_cast<SmartData::IAttribute *>(options));
        if (it.IsValid())
        {
            temporary.tag = attrB.IAttribute::GetTypeTag();
            do
            {
                if (static_cast<SmartData::IAttribute *>(it.GetValue())->GetTypeTag() == temporary.tag)
                {
                    attrB.SetFromAttribute(it.GetValue());
                    GFxValue args[2];
                    args[0].SetStringW(static_cast<ECBase::ECString *>(it.GetName())->c_str());
                    args[1].SetBoolean(attrB.Get());
                    movie->Invoke("DebugOptions.AddToggle", 0, args, 2);
                }
                else if (static_cast<SmartData::IAttribute *>(it.GetValue())->GetTypeTag() ==
                         attrI.IAttribute::GetTypeTag())
                {
                    attrI.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetStringW(static_cast<ECBase::ECString *>(it.GetName())->c_str());
                    args[1].SetNumber(attrI.Get());
                    args[2].SetNumber(options->GetSliderRange(it.GetName())[0]);
                    args[3].SetNumber(options->GetSliderRange(it.GetName())[1]);
                    movie->Invoke("DebugOptions.AddSlider", 0, args, 4);
                }
                else if (static_cast<SmartData::IAttribute *>(it.GetValue())->GetTypeTag() == attrF.GetTypeTag())
                {
                    attrF.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetStringW(static_cast<ECBase::ECString *>(it.GetName())->c_str());
                    args[1].SetNumber(attrF.Get());
                    args[2].SetNumber(options->GetSliderRange(it.GetName())[0]);
                    args[3].SetNumber(options->GetSliderRange(it.GetName())[1]);
                    movie->Invoke("DebugOptions.AddSlider", 0, args, 4);
                }
                it.MoveNext();
            } while (it.IsValid());
        }
    }
}

// FUNCTION: 0x0072A970
void GUI::GUIDebugOptions::RegisterHandler_TestMessage()
{
    TestHandler *handler = new TestHandler;
    if ((TestMessage::GetType::s_guard & 1) == 0)
    {
        TestMessage::GetType::s_guard |= 1;
        TestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &TestMessage::s_classInfo, handler);
}

// FUNCTION: 0x0072A9F0
void GUI::GUIDebugOptions::RegisterMessageHandlers()
{
    GUI::GUIDebugOptions *self = (GUI::GUIDebugOptions *)MessageRegistry::Get();
    self->RegisterHandler_TestMessage();
}

// FUNCTION: 0x0072AA00
GUI::GUIDebugOptions::~GUIDebugOptions()
{
}

// FUNCTION: 0x0072AB50
Messages::ClassInfo *GUI::GUIDebugOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072AB80 SmartData::Attribute<CCCreature*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072ABB0 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// The inherited declaration returns int, but this override leaves EAX
// unspecified.
// FUNCTION: 0x0072ABE0
void GUI::GUIDebugOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIDebugOptions::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0072AC50 SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072ACD0 SmartData::Attribute<ECBase::ECDynArray<CCCreature*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072AD50
GUI::GUIDebugOptions::GUIDebugOptions(const GUIDebugOptions &other)
    : GUIScene(other), debugFlag(other.debugFlag), reservedCreatureD0(other.reservedCreatureD0),
      reservedCreatureE0(other.reservedCreatureE0), reservedCreatureF0(other.reservedCreatureF0),
      reservedCreature100(other.reservedCreature100), reservedCreatureList110(other.reservedCreatureList110),
      reservedObjectId12C(other.reservedObjectId12C), reservedObjectId13C(other.reservedObjectId13C),
      reservedObjectRef14C(other.reservedObjectRef14C), reservedObjectRef15C(other.reservedObjectRef15C),
      reservedObjectIdList16C(other.reservedObjectIdList16C)
{
}

// FUNCTION: 0x0072AE90
SmartData::SmartObject *GUI::GUIDebugOptions::Clone()
{
    return new GUIDebugOptions(*this);
}

// FUNCTION: 0x0072AF00 MessageFactoryRegistry::RegisterText<TestMessage>

// FUNCTION: 0x0072AFC0
GUI::GUIDebugOptions::GUIDebugOptions()
    : GUIScene(L"DebugOptions", L"DebugOptions", 8, 0, 0), debugFlag(false),
      reservedCreatureD0(static_cast<CCCreature *>(0)), reservedCreatureE0(static_cast<CCCreature *>(0)),
      reservedCreatureF0(static_cast<CCCreature *>(0)), reservedCreature100(static_cast<CCCreature *>(0)),
      reservedCreatureList110(ECBase::ECDynArray<CCCreature *>(0)), reservedObjectId12C(0u), reservedObjectId13C(0u),
      reservedObjectRef14C(0u), reservedObjectRef15C(0u), reservedObjectIdList16C(ECBase::ECDynArray<unsigned int>(0))
{
    MessageFactoryRegistry::Get()->RegisterText<TestMessage>(L"TestMessage");
}

// FUNCTION: 0x0072B1C0
GUI::GUIArmyControl::GUIArmyControl() : GUIScene(L"ArmyControl", L"ArmyControl", 1, 0, 0)
{
}

// FUNCTION: 0x0072B280
GUI::GUIArmyControl::~GUIArmyControl()
{
}

// FUNCTION: 0x0072B2A0
void GUI::GUIArmyControl::OnShow()
{
    GUIScene::OnShow();
}

// FUNCTION: 0x0072B2E0
Messages::ClassInfo *GUI::GUIArmyControl::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
// FUNCTION: 0x0072B330
void GUI::GUIArmyControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072B370
SmartData::SmartObject *GUI::GUIArmyControl::Clone()
{
    return new GUIArmyControl(*this);
}

namespace GUI
{
// FUNCTION: 0x0072B3F0
GUIPartyPicker::GUIPartyPicker() : GUIScene(L"PartyPicker", L"PartyPicker", 3, 0, 0)
{
}

// FUNCTION: 0x0072B4B0
GUIPartyPicker::~GUIPartyPicker()
{
}

// FUNCTION: 0x0072B500
Messages::ClassInfo *GUIPartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072B550
void GUIPartyPicker::Close()
{
    GUIScene::Close();
    g_clientExoApp->SetPaused(wasPaused, false);
}

// FUNCTION: 0x0072B570
void GUIPartyPicker::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072B5B0
void GUIPartyPicker::OnShow()
{
    g_clientExoApp->GetParty()->BuildPartyPickerList();
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(false, false);
    GUIScene::OnShow();
}

// FUNCTION: 0x0072B600
SmartData::SmartObject *GUIPartyPicker::Clone()
{
    return new GUIPartyPicker(*this);
}

} // namespace GUI

// From src/Scripting/0x0072B690_GUI_GUITournamentScoreboard_ForScript_SetTournamentScoreboardEntry.cpp
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index,
                                                                          const ECBase::ECString &name, bool defeated,
                                                                          bool isPlayer)
{
    if (index < 0xf)
    {
        ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
        (*entries->GetOrDefault(index))->name.Set(name);
        (*entries->GetOrDefault(index))->defeated.Set(defeated);
        (*entries->GetOrDefault(index))->isPlayer.Set(isPlayer);
    }
}

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry() : name(ECBase::ECString()), defeated(false), isPlayer(false)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Defeated", &defeated);
    AddNamedMember(L"IsPlayer", &isPlayer);
}

// FUNCTION: 0x0072BB00 std::vector<?>::operator=

// FUNCTION: 0x0072BC30 ECBase::ECDynArray<?>::operator=

// FUNCTION: 0x0072BCD0
GUI::GUITournamentScoreboard::GUITournamentScoreboard()
    : GUIScene(L"TournamentScoreboard", L"TournamentScoreboard", 5, 0, 0),
      GUITournamentScoreboard_data(ECBase::ECDynArray<TournamentScoreboardEntry *>(0))
{
    ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
    entries->ReserveIfAboveSize(15);
    for (int remaining = 15; remaining != 0; --remaining)
    {
        entries->push_back(new TournamentScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"TournamentScoreboard", this);
    AddNamedMember(L"Entries", &GUITournamentScoreboard_data);
}

// FUNCTION: 0x0072BF80
Messages::ClassInfo *GUI::GUITournamentScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
// FUNCTION: 0x0072BFB0
void GUI::GUITournamentScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard &other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}

// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard()
{
    GUITournamentScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072C180
SmartData::SmartObject *GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}

// FUNCTION: 0x0072B930 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072B9B0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072BA30 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072BA50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072BAA0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetValue()
{
    GUI::TournamentScoreboardEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0072BC50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072BFF0 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <>
bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
