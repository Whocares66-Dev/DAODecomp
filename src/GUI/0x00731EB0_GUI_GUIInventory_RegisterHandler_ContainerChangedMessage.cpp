// Candidate for 0x00731EB0 GUI::GUIInventory::RegisterHandler_ContainerChangedMessage.
#include <vector>
#define GetClassInfo ObserverGetClassInfo
#include "Messages/MessageReceiver.h"
#define std ObserverStd
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef std
#define ClassInfo ObserverClassInfo
#define MessageReceiver ObserverMessageReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#undef ClassInfo
#undef GetClassInfo
#define ClassInfo MessageClassInfo
#include "ContainerChangedMessage.h"
#undef ClassInfo
#define std RegistryStd
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "Messages/Private/MessageHandler.h"
#define GUIInventory HandlerGUIInventory
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIInventory

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int size) { return operator_new(size); }
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};
class GUIInventory : public GUIScene {
public:
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_ContainerChangedMessage(const ContainerChangedMessage& msg);
    void RegisterHandler_ContainerChangedMessage();
};
}
GUI::GUIInventory::ClassNode GUI::GUIInventory::s_classInfo;
unsigned ContainerChangedMessage::GetType::s_guard;
unsigned GUI::GUIInventory::GetClassInfo::s_guard;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::HandlerGUIInventory, ContainerChangedMessage,
    &GUI::HandlerGUIInventory::HandleMessage> ContainerHandler;
template<> inline ContainerHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Method)(const ContainerChangedMessage&);
    Method fn = &GUI::GUIInventory::HandleMessage_ContainerChangedMessage;
    *reinterpret_cast<Method*>(&handlerFn) = fn;
}
// FUNCTION: 0x00731EB0
void GUI::GUIInventory::RegisterHandler_ContainerChangedMessage()
{
    ContainerHandler* h = new ContainerHandler();
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0) {
        ContainerChangedMessage::GetType::s_guard = ContainerChangedMessage::GetType::s_guard | 1;
        ContainerChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard = GUIInventory::GetClassInfo::s_guard | 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUIInventory::s_classInfo,
        (unsigned int*)&ContainerChangedMessage::s_classInfo, (unsigned int)h);
}



