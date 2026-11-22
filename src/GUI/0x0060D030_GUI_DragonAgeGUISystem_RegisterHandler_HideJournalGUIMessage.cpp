#include <string.h>
void* operator_new(unsigned int size);
// Keep the previously adopted observer declaration isolated from the STL-backed one.
#define std ObserverStd
#define Observer LegacyObserver
#include "Messages/Observer.h"
#undef Observer
#undef std
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#define GUISystem GUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
#include "Messages/Private/MessageHandler.h"
#define ClassInfo MessageClassInfo
#include "GUI/HideJournalGUIMessage.h"
#undef ClassInfo
#define std RegistryStd
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}
class IGUISystem : public SmartData::SmartObject {
public:
    static Messages::ClassInfo* StaticClassIdPtr();
};
namespace GUI {
class GUISystem : public IGUISystem {
public:
    virtual Messages::ClassInfo* GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem {
public:
    virtual Messages::ClassInfo* GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage(const HideJournalGUIMessage& message);
    void RegisterHandler_HideJournalGUIMessage();
    static Messages::ClassInfo s_classInfo;
};
inline void* HideJournalGUIMessage::GetType() {
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
}
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<>
inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage>::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::HideJournalGUIMessage&) = &GUI::DragonAgeGUISystem::HandleMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}
}}
// FUNCTION: 0x0060D030
void GUI::DragonAgeGUISystem::RegisterHandler_HideJournalGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem,
        HideJournalGUIMessage, &DragonAgeGUISystem::HandleMessage> Handler;
    Handler* h = new Handler;
    reg->Register(reinterpret_cast<unsigned int*>(DragonAgeGUISystem::GetClassInfo()),
        reinterpret_cast<unsigned int*>(static_cast<HideJournalGUIMessage*>(0)->HideJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}



