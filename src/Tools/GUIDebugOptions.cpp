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

extern CClientOptions *g_ClientOptions;
extern GUI::ScaleformManager *g_scaleformManager;

Messages::ClassInfo GUI::GUIDebugOptions::s_classInfo = {-1, 0};

template <> void MessageFactoryRegistry::RegisterText<TestMessage>(const ECBase::ECString &name);
template <> ECBase::ECDynArray<CCCreature *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int count);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, TestMessage,
                                                        &GUI::GUIDebugOptions::HandleMessage>
    TestHandler;

template <> inline TestHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIDebugOptions::*Callback)(const TestMessage &);
    // The receiver's member pointer occupies the handler's function and
    // adjustment words.
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIDebugOptions::HandleMessage;
}

bool GUI::GUIDebugOptions::HandleMessage(const TestMessage &)
{
    return true;
}

// FUNCTION: 0x0072A470
void GUI::GUIDebugOptions::Close()
{
    GUIScene::Close();
    CommitOptionsMessage msg;
    g_ClientOptions->HandleMessage_CommitOptionsMessage(msg);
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
    reinterpret_cast<MessageRegistry *>(this)->Register(reinterpret_cast<unsigned int *>(&s_classInfo),
                                                        reinterpret_cast<unsigned int *>(&TestMessage::s_classInfo),
                                                        reinterpret_cast<unsigned int>(handler));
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

// The inherited declaration returns int, but this override leaves EAX
// unspecified.
#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x0072ABE0
int GUI::GUIDebugOptions::RegisterClass()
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
#pragma warning(pop)

// FUNCTION: 0x0072AD50
GUI::GUIDebugOptions::GUIDebugOptions(const GUIDebugOptions &other)
    : GUIScene(other), unkC0(other.unkC0), unkD0(other.unkD0), unkE0(other.unkE0), unkF0(other.unkF0),
      unk100(other.unk100), unk110(other.unk110), unk12C(other.unk12C), unk13C(other.unk13C), unk14C(other.unk14C),
      unk15C(other.unk15C), unk16C(other.unk16C)
{
}

// FUNCTION: 0x0072AE90
SmartData::SmartObject *GUI::GUIDebugOptions::Clone()
{
    return new GUIDebugOptions(*this);
}

// FUNCTION: 0x0072AFC0
GUI::GUIDebugOptions::GUIDebugOptions()
    : GUIScene(L"DebugOptions", L"DebugOptions", 8, 0, 0), unkC0(false), unkD0(static_cast<CCCreature *>(0)),
      unkE0(static_cast<CCCreature *>(0)), unkF0(static_cast<CCCreature *>(0)), unk100(static_cast<CCCreature *>(0)),
      unk110(ECBase::ECDynArray<CCCreature *>(0)), unk12C(0u), unk13C(0u), unk14C(0u), unk15C(0u),
      unk16C(ECBase::ECDynArray<unsigned int>(0))
{
    MessageFactoryRegistry::Get()->RegisterText<TestMessage>(L"TestMessage");
}
