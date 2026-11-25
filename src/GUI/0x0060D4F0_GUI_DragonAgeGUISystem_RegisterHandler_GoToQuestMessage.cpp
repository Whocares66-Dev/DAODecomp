#include <vector>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GUI/GoToQuestMessage.h"
#include "MessageRegistry.h"
// The catalog supplies callback interfaces rather than complete GUI systems.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

#include "IGUISystem.h"
namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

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
    void* storage = ::operator new(0x10);
    QuestHandler* h = storage ? new(storage) QuestHandler : 0;
    if ((GoToQuestMessage::GetType::s_guard & 1) == 0) {
        GoToQuestMessage::GetType::s_guard |= 1;
        GoToQuestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GoToQuestMessage::s_classInfo, (unsigned int)h);
}
