// The original translation unit of the object 0x0072A470..0x0072B1C0 (tools/tu_map.py), functions in exe order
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
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/MemberIterator.h"
#include "TestMessage.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

Messages::ClassInfo TestMessage::s_classInfo = {-1, 0};
unsigned int TestMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUIDebugOptions::s_classInfo = {-1, 0};

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<unsigned int> >::InternalStorage(
    const ECBase::ECDynArray<unsigned int> &initialValue)
    : value(initialValue)
{
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

bool GUI::GUIDebugOptions::HandleMessage(const TestMessage &)
{
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, TestMessage,
                                                        &GUI::GUIDebugOptions::HandleMessage>
    TestHandler;

template <> inline TestHandler::MemberFunctionMessageHandler()
{
    bool (GUI::GUIDebugOptions::*cb)(const TestMessage &) = &GUI::GUIDebugOptions::HandleMessage;
    memcpy(&handlerFn, &cb, sizeof(cb));
}

// FUNCTION: 0x0072A2C0
void *TestMessage::Create()
{
    TestMessage *p = new TestMessage();
    return p;
}

// FUNCTION: 0x0072A340
void *TestMessage::GetType()
{
    if ((TestMessage::GetType::s_guard & 1) == 0)
    {
        TestMessage::GetType::s_guard = TestMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x0072A370
void *TestMessage::Clone()
{
    TestMessage *p = new TestMessage(*this);
    return p;
}

// FUNCTION: 0x0072A3E0
void TestMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x0072A400
void *TestMessage::GetName()
{
    static ECBase::ECString s_name(L"TestMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void TestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&value);
}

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
