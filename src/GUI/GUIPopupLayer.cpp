#include "PCH/GUIPCH.h"
#include "GUI/GUIPopupLayer.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"
#include "SmartData/TokenManager.h"

extern CClientExoApp *g_clientExoApp;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

Messages::ClassInfo ScriptDialogResultMessage::s_classInfo = {-1, 0};
unsigned int ScriptDialogResultMessage::GetType::s_guard;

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

// FUNCTION: 0x00709080
void *ScriptDialogResultMessage::Create()
{
    return new ScriptDialogResultMessage();
}

// FUNCTION: 0x00709100
void *ScriptDialogResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00709130
void *ScriptDialogResultMessage::Clone()
{
    return new ScriptDialogResultMessage(*this);
}

// FUNCTION: 0x007091B0
void ScriptDialogResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x007091D0
void ScriptDialogResultMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.dialogId);
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.resultCode);
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.targetObjectId);
}

// FUNCTION: 0x00709210
void *ScriptDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ScriptDialogResultMessage");
    return &s_name;
}

// FUNCTION: 0x00709280
void GUI::GUIPopupLayer::SetPopupData(void *popupData)
{
    ResetPopup();
    int count = 0;
    PopupData *data = static_cast<PopupData *>(popupData);
    LocString *label = data->locs28;
    do
    {
        const ECBase::ECString *text = label->GetText();
        if (text->size() == 0)
            break;
        ++count;
        ++label;
    } while (count < 4);

    SetPopupAttribute(a0e8, count);
    (&a0c0)->Set(*data->first.GetText());
    (&a210)->Set(*data->locs28[0].GetText());
    (&a260)->Set(*data->locs28[1].GetText());
    (&a2b0)->Set(*data->locs28[2].GetText());
    (&a300)->Set(*data->locs28[3].GetText());
    SetPopupAttribute(a238, data->slots[0]);
    SetPopupAttribute(a288, data->slots[1]);
    SetPopupAttribute(a2d8, data->slots[2]);
    SetPopupAttribute(a328, data->slots[3]);
    SetPopupAttribute(a0f8, static_cast<unsigned char>(data->showInputBox));
    (&a108)->Set(*data->tail13c.GetText());
}

// FUNCTION: 0x00709400
GUI::GUIPopupLayer::~GUIPopupLayer()
{
}

// FUNCTION: 0x00709610
inline Messages::ClassInfo *GUI::GUIPopupLayer::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00709640 SmartData::Attribute<unsigned int,ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00709670
GUI::GUIPopupLayer::GUIPopupLayer(const GUIPopupLayer &other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), a0f8(other.a0f8), a108(other.a108), a130(other.a130),
      a140(other.a140), a150(other.a150), a178(other.a178), a1a0(other.a1a0), a1c8(other.a1c8), a1f0(other.a1f0),
      a200(other.a200), a210(other.a210), a238(other.a238), a260(other.a260), a288(other.a288), a2b0(other.a2b0),
      a2d8(other.a2d8), a300(other.a300), a328(other.a328), a350(other.a350), a360(other.a360), a370(other.a370)
{
}

// FUNCTION: 0x007098C0
bool GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage(const ScriptDialogResultMessage &message)
{
    bool result = false;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        ObjectId moduleId = module->CGameObject_data.Get();
        ObjectId creatureId = g_clientExoApp->GetControlledCreatureId();
        CScriptEvent *event = new CScriptEvent();
        event->creator = creatureId;
        event->SetObject(0, message.ScriptDialogResultMessage_data.targetObjectId);
        event->type = 0x4c;
        event->SetInteger(0, message.ScriptDialogResultMessage_data.dialogId);
        event->SetInteger(1, message.ScriptDialogResultMessage_data.resultCode);
        event->SetString(0, a108.GetValueAddress());
        g_clientExoApp->aiMaster->DeliverNow(moduleId, moduleId, 10, event);

        IGUISystem *guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0)
        {
            DialogBoxClosedMessage closed;
            Messages::Send(&closed, guiSystem);
        }
        result = true;
    }
    return result;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage,
                                                        &GUI::GUIPopupLayer::HandleMessage>
    PopupResultHandler;

template <> inline PopupResultHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage);
}

// FUNCTION: 0x00709A00
void GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage()
{
    PopupResultHandler *handler = new PopupResultHandler;
    if ((ScriptDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        ScriptDialogResultMessage::GetType::s_guard |= 1;
        ScriptDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(info, &ScriptDialogResultMessage::s_classInfo, handler);
}

// FUNCTION: 0x00709A80
SmartData::SmartObject *GUI::GUIPopupLayer::Clone()
{
    return new GUIPopupLayer(*this);
}

// FUNCTION: 0x00709B10
void GUI::GUIPopupLayer::RegisterMessageHandlers()
{
    GUIPopupLayer *self = reinterpret_cast<GUIPopupLayer *>(MessageRegistry::Get());
    self->RegisterHandler_ScriptDialogResultMessage();
}

// FUNCTION: 0x00709B20
inline void GUI::GUIPopupLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartObject::RegisterClass();
        }
        GUIPopupLayer::RegisterMessageHandlers();
    }
}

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

// FUNCTION: 0x00709B70 MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>

// FUNCTION: 0x00709C30
GUI::GUIPopupLayer::GUIPopupLayer()
    : GUIScene(L"PopupLayer", L"PopupLayer", 7, 0, 0x20), a0e8(0), a0f8(0), a130(0), a140(0), a1f0(0), a200(0), a350(0),
      a360(0), a370(static_cast<unsigned int>(-1))
{
    RegisterPopupToken(L"GUIPopupLayer", this);
    AddNamedMember(L"DialogBoxText", &a0c0);
    AddNamedMember(L"NumButtons", &a0e8);
    AddNamedMember(L"InputBox", &a0f8);
    AddNamedMember(L"InputText", &a108);
    AddNamedMember(L"Filter", &a130);
    AddNamedMember(L"Checkbox", &a140);
    AddNamedMember(L"CheckboxText", &a150);
    AddNamedMember(L"CheckboxControlledAttribute", &a178);
    AddNamedMember(L"PickerList", &a1a0);
    AddNamedMember(L"PickerDescriptions", &a1c8);
    AddNamedMember(L"PickerDefault", &a1f0);
    AddNamedMember(L"PickerResult", &a200);
    AddNamedMember(L"Label0", &a210);
    AddNamedMember(L"Callback0", &a238);
    AddNamedMember(L"Label1", &a260);
    AddNamedMember(L"Callback1", &a288);
    AddNamedMember(L"Label2", &a2b0);
    AddNamedMember(L"Callback2", &a2d8);
    AddNamedMember(L"Label3", &a300);
    AddNamedMember(L"Callback3", &a328);
    AddNamedMember(L"ItemSplitAmount", &a350);
    AddNamedMember(L"ItemSplitMax", &a360);
    AddNamedMember(L"ItemStack", &a370);
    RegisterPopupResultMessage(L"ScriptDialogResultMessage");
}
