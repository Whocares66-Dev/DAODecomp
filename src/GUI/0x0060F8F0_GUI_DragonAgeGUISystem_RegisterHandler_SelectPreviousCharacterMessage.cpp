#include "Messages/MessageObserver.h"
// Observer.h and MessageObserver.h carry independent observer declarations.
#define std ObservableContainers
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef std
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#define ClassInfo MessageClassInfo
#include "SelectPreviousCharacterMessage.h"
#undef ClassInfo

#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
#include "Messages/Private/MessageHandler.h"

namespace SmartData { class SmartObject : public Messages::MessageObserver { public: int unk0; }; }
class IGUISystem : public SmartData::SmartObject {
public:
    static void* StaticClassIdPtr();
};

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


Messages::ClassInfo GUI::GUISystem::s_classInfo;
Messages::ClassInfo GUI::DragonAgeGUISystem::s_classInfo;
Messages::MessageClassInfo Messages::Message::s_classInfo;
Messages::MessageClassInfo Messages::GameMessage::s_classInfo;
Messages::MessageClassInfo SelectPreviousCharacterMessage::s_classInfo;
unsigned int Messages::GameMessage::GetType::s_guard;
unsigned int SelectPreviousCharacterMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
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
    void* memory = operator_new(sizeof(Handler));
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
