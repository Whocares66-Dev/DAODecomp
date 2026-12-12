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

Messages::ClassInfo GUI::GUIDebugOptions::s_classInfo = {-1, 0};

bool GUI::GUIDebugOptions::HandleMessage(const TestMessage &)
{
    return true;
}

// FUNCTION: 0x0072A2C0
Messages::Message *TestMessage::Create()
{
    return new TestMessage();
}

// FUNCTION: 0x0072A340
Messages::ClassInfo *TestMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072A370
Messages::Message *TestMessage::Clone()
{
    return new TestMessage(*this);
}

// FUNCTION: 0x0072A3E0
void TestMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x0072A400
ECBase::ECString *TestMessage::GetName()
{
    static ECBase::ECString s_name(L"TestMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void TestMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&value);
}

// FUNCTION: 0x0072A470
void GUI::GUIDebugOptions::Close()
{
    GUIScene::Close();
    CommitOptionsMessage msg;
    g_ClientOptions->HandleMessage(msg);
}

// FUNCTION: 0x0072A4E0 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// The float attribute's type tag (the address library files this under another attribute type): the
// address of an .rdata constant. OnShow calls it.
// FUNCTION: 0x0072A510
template <> inline __declspec(noinline) const int *SmartData::Attribute<float>::GetTypeTag()
{
    return SmartData::Detail::AttributeTag<SmartData::Attribute<float> >::Get(this);
}

// FUNCTION: 0x0072A530 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072A590 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::RemoveMember

// FUNCTION: 0x0072A5C0
void GUI::GUIDebugOptions::OnShow()
{
    GUIScene::OnShow();
    GuiMovie *movie = g_scaleformManager->FindMovie(*filename.GetValueAddress());
    if (movie)
    {
        SmartData::Attribute<bool> attrB(false);
        SmartData::Attribute<int> attrI(0);
        SmartData::Attribute<float> attrF(0.0f);
        DebugOptions *options = &g_ClientOptions->debugOptions;
        SmartData::MemberIterator it(options);
        if (it.IsValid())
        {
            const int *boolTag = attrB.GetTypeTag();
            do
            {
                if (it.GetValue()->GetTypeTag() == boolTag)
                {
                    attrB.SetFromAttribute(it.GetValue());
                    GFxValue args[2];
                    args[0].SetStringW(it.GetName()->c_str());
                    args[1].SetBoolean(attrB.Get());
                    movie->Invoke("DebugOptions.AddToggle", 0, args, 2);
                }
                else if (it.GetValue()->GetTypeTag() == attrI.GetTypeTag())
                {
                    attrI.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetStringW(it.GetName()->c_str());
                    args[1].SetNumber(attrI.Get());
                    args[2].SetNumber(options->GetSliderRange(it.GetName())[0]);
                    args[3].SetNumber(options->GetSliderRange(it.GetName())[1]);
                    movie->Invoke("DebugOptions.AddSlider", 0, args, 4);
                }
                else if (it.GetValue()->GetTypeTag() == attrF.GetTypeTag())
                {
                    attrF.SetFromAttribute(it.GetValue());
                    GFxValue args[4];
                    args[0].SetStringW(it.GetName()->c_str());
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

// FUNCTION: 0x0072A970 MessageRegistry::RegisterHandler<GUI::GUIDebugOptions,TestMessage,{GUI::GUIDebugOptions::HandleMessage,0}>

// FUNCTION: 0x0072A9F0
void GUI::GUIDebugOptions::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<GUI::GUIDebugOptions, TestMessage, &GUI::GUIDebugOptions::HandleMessage>();
}

// FUNCTION: 0x0072AA00
GUI::GUIDebugOptions::~GUIDebugOptions()
{
}

// FUNCTION: 0x0072AB20 [thunk]:GUI::GUIDebugOptions::`vector deleting destructor'
// FUNCTION: 0x0072AB30 [thunk]:GUI::GUIDebugOptions::`vector deleting destructor'
// FUNCTION: 0x0072AB40 [thunk]:GUI::GUIDebugOptions::`vector deleting destructor'

// FUNCTION: 0x0072AB50
Messages::ClassInfo *GUI::GUIDebugOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072AB80 SmartData::Attribute<CCCreature*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072ABB0 SmartData::Attribute<CCCreature*,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072ABE0
void GUI::GUIDebugOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIDebugOptions::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0072AC30 GUI::GUIDebugOptions::`scalar deleting destructor'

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
    : GUIScene(L"DebugOptions", L"DebugOptions", 8, 0, 0), reservedCreatureList110(ECBase::ECDynArray<CCCreature *>()),
      reservedObjectIdList16C(ECBase::ECDynArray<unsigned int>())
{
    MessageFactoryRegistry::Get()->RegisterText<TestMessage>(L"TestMessage");
}
