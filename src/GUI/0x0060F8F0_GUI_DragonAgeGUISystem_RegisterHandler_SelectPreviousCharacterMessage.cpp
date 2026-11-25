#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/MessageObserver.h"
// Observer.h and MessageObserver.h carry independent observer declarations.
#include "Messages/Observer.h"
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#include "SelectPreviousCharacterMessage.h"

#include "MessageRegistry.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
#include "Messages/Private/MessageHandler.h"


#include "IGUISystem.h"

namespace GUI {
class GUISystem : public IGUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline virtual Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};

class DragonAgeGUISystem : public GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline virtual Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage_SelectPreviousCharacterMessage(const SelectPreviousCharacterMessage& message);
    void RegisterHandler_SelectPreviousCharacterMessage();
};
}


Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo SelectPreviousCharacterMessage::s_classInfo;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    SelectPreviousCharacterMessage, &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage> PreviousCharacterHandler;
template<> inline PreviousCharacterHandler::MemberFunctionMessageHandler() {}
__forceinline PreviousCharacterHandler* ConstructHandler(PreviousCharacterHandler* h,
    bool (GUI::DragonAgeGUISystem::*callback)(const SelectPreviousCharacterMessage&)) {
    h->PreviousCharacterHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SelectPreviousCharacterMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x0060F8F0
void GUI::DragonAgeGUISystem::RegisterHandler_SelectPreviousCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectPreviousCharacterMessage, &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage> Handler;
    void* memory = ::operator new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage);
    } else {
        h = 0;
    }
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    GUI::DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::DragonAgeGUISystem::s_classInfo), reinterpret_cast<unsigned int*>(&SelectPreviousCharacterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
