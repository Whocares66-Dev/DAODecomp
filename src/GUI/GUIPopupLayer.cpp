#include "GUI/GUIPopupLayer.h"

#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIPopupLayer::s_classInfo = {-1, 0};

template <class T, template <class> class Lookup>
static __forceinline void SetPopupAttribute(SmartData::Attribute<T, Lookup> &attribute,
                                            typename SmartData::AttributeArg<T>::Type value)
{
    attribute.Set(value);
}

// FUNCTION: 0x00708C70
void GUI::GUIPopupLayer::ResetPopup()
{
    SetPopupAttribute(a0c0, L"");
    SetPopupAttribute(a0e8, 0);
    SetPopupAttribute(a0f8, 0);
    SetPopupAttribute(a108, L"");
    SetPopupAttribute(a140, 0);
    SetPopupAttribute(a150, L"");
    SetPopupAttribute(a178, L"");
    SetPopupAttribute(a1a0, L"");
    SetPopupAttribute(a1c8, L"");
    SetPopupAttribute(a1f0, 0);
    SetPopupAttribute(a200, 0);
    SetPopupAttribute(a210, L"");
    SetPopupAttribute(a238, L"");
    SetPopupAttribute(a260, L"");
    SetPopupAttribute(a288, L"");
    SetPopupAttribute(a2b0, L"");
    SetPopupAttribute(a2d8, L"");
    SetPopupAttribute(a300, L"");
    SetPopupAttribute(a328, L"");
    SetPopupAttribute(a350, 0);
    SetPopupAttribute(a360, 0);
    SetPopupAttribute(a370, static_cast<unsigned int>(-1));
    SetPopupAttribute(a130, 0);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage,
                                                        &GUI::GUIPopupLayer::HandleMessage>
    PopupResultHandler;

template <> inline PopupResultHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPopupLayer::*Callback)(const ScriptDialogResultMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage;
}

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00709B20
int GUI::GUIPopupLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartObject::RegisterClass();
        }
        GUIPopupLayer::RegisterMessageHandlers();
    }
} // HACK(0x00709B20): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

static __forceinline void RegisterPopupToken(const ECBase::ECString &name, GUI::GUIPopupLayer *layer)
{
    SmartData::TokenManager::Get()->RegisterToken(name, layer);
}

static __forceinline void RegisterPopupResultMessage(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(name);
}

// The compiler sees the int constructor's body while keeping its call out of
// line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

// Both scalar constructors let VC8 reuse the argument's temporary stack slot.
template <>
__declspec(noalias) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(
    const unsigned int &initialValue) throw();
