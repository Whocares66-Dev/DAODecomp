#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GUI/GoToQuestMessage.h"
// Adapt the legacy sender and vector declarations to coexist with Observer.
#define Messages RegistryMessageSender
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef vector
#undef Messages
// The catalog supplies callback interfaces rather than complete GUI systems.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
class GUISystem {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_GoToQuestMessage(const GoToQuestMessage& message);
    void RegisterHandler_GoToQuestMessage();
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
}
Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo;
unsigned int GUI::GoToQuestMessage::GetType::s_guard;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToQuestMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage> QuestHandler;
namespace Messages { namespace Private {
template<> __forceinline QuestHandler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToQuestMessage&))(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage;
}
} }
// FUNCTION: 0x0060D4F0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToQuestMessage()
{
    void* storage = operator_new(0x10);
    QuestHandler* h = storage ? new(storage) QuestHandler : 0;
    if ((GoToQuestMessage::GetType::s_guard & 1) == 0) {
        GoToQuestMessage::GetType::s_guard |= 1;
        GoToQuestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GoToQuestMessage::s_classInfo, (unsigned int)h);
}
