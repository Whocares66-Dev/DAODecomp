// The original translation unit of the object 0x00720010..0x00720750 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIItemExamine.h"
#include "CClientExoApp.h"
#include "GUI/DragonAgeGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ShowItemExamineMessage.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo ShowItemExamineMessage::s_classInfo = {-1, 0};
unsigned int ShowItemExamineMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUIItemExamine::s_classInfo = {-1, 0};

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIItemExamine, ShowItemExamineMessage,
                                                        &GUI::GUIItemExamine::HandleMessage>
    ExamineHandler;

// FUNCTION: 0x0071FD60
ShowItemExamineMessage::ShowItemExamineMessage()
{
    flag20 = false;
    flag21 = false;
}

// FUNCTION: 0x0071FDC0
ShowItemExamineMessage::ShowItemExamineMessage(const ShowItemExamineMessage &other)
    : Messages::Message(other), name(other.name)
{
    flag20 = other.flag20;
    flag21 = other.flag21;
}

// FUNCTION: 0x0071FE30
void *ShowItemExamineMessage::Create()
{
    return new ShowItemExamineMessage();
}

// FUNCTION: 0x0071FEA0
void *ShowItemExamineMessage::GetType()
{
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0)
    {
        ShowItemExamineMessage::GetType::s_guard = ShowItemExamineMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x0071FED0
void *ShowItemExamineMessage::Clone()
{
    return new ShowItemExamineMessage(*this);
}

// FUNCTION: 0x0071FF40
void ShowItemExamineMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x0071FF60
void ShowItemExamineMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadString(&this->name);
    ((Messages::DataStream *)stream)->ReadBool(&this->flag20);
    ((Messages::DataStream *)stream)->ReadBool(&this->flag21);
}

// FUNCTION: 0x0071FFA0
void *ShowItemExamineMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowItemExamineMessage");
    return &s_name;
}

namespace GUI
{
// FUNCTION: 0x00720010
bool GUIItemExamine::HandleMessage_ShowItemExamineMessage(const ShowItemExamineMessage &message)
{
    // The message's string uses the engine allocator in the executable.
    attr0xC0.Set(reinterpret_cast<const ECBase::ECString &>(message.name));
    attr0xE8.Set(message.flag20);
    attr0xF8.Set(message.flag21);
    DragonAgeGUISystem *guiSystem = static_cast<DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (guiSystem)
    {
        guiSystem->ShowAndPushScene(0x3a);
    }
    return true;
}

} // namespace GUI

template <> inline ExamineHandler::MemberFunctionMessageHandler()
{
    typedef Messages::Private::MessageHandler HandlerBase;
    typedef bool (GUI::GUIItemExamine::*Callback)(const ShowItemExamineMessage &);
    // VC8 stores a multiple-inheritance member pointer as a function pointer and
    // a this adjustment.
    typedef char CallbackStorageCheck[sizeof(Callback) == sizeof(handlerFn) + sizeof(adjust) &&
                                              offsetof(HandlerBase, adjust) ==
                                                  offsetof(HandlerBase, handlerFn) + sizeof(handlerFn)
                                          ? 1
                                          : -1];
    Callback callback = &GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage;
    memcpy(&handlerFn, &callback, sizeof(callback));
}

namespace GUI
{

// FUNCTION: 0x00720080
GUIItemExamine::~GUIItemExamine()
{
}

// FUNCTION: 0x00720150
Messages::ClassInfo *GUIItemExamine::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00720180
GUIItemExamine::GUIItemExamine(const GUIItemExamine &other)
    : GUIScene(other), attr0xC0(other.attr0xC0), attr0xE8(other.attr0xE8), attr0xF8(other.attr0xF8)
{
}

// FUNCTION: 0x00720230
void GUIItemExamine::RegisterHandler_ShowItemExamineMessage()
{
    ExamineHandler *handler = new ExamineHandler;
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0)
    {
        ShowItemExamineMessage::GetType::s_guard |= 1;
        ShowItemExamineMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &ShowItemExamineMessage::s_classInfo, handler);
}

// FUNCTION: 0x007202B0
SmartData::SmartObject *GUIItemExamine::Clone()
{
    return new GUIItemExamine(*this);
}

// FUNCTION: 0x00720340
void GUIItemExamine::RegisterMessageHandlers()
{
    // The registration helper receives the registry in the member-call receiver
    // register.
    GUIItemExamine *registry = reinterpret_cast<GUIItemExamine *>(MessageRegistry::Get());
    registry->RegisterHandler_ShowItemExamineMessage();
}

// RegisterClass leaves the return register unspecified.

// FUNCTION: 0x00720350
void GUIItemExamine::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIItemExamine::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007203A0 MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>

// FUNCTION: 0x00720460
GUIItemExamine::GUIItemExamine()
    : GUIScene(L"ItemExamine", L"ItemExamine", 4, 0, 0x20), attr0xC0(L""), attr0xE8(false), attr0xF8(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIItemExamine", this);
    AddNamedMember(L"ItemToken", &attr0xC0);
    AddNamedMember(L"RightSide", &attr0xE8);
    AddNamedMember(L"CheckRequirements", &attr0xF8);
    MessageFactoryRegistry::Get()->RegisterText<ShowItemExamineMessage>(L"ShowItemExamineMessage");
}
} // namespace GUI
