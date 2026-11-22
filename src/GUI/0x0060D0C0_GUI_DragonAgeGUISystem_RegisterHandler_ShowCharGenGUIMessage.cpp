// Isolate the registry's legacy global send facade and vector declarations.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowCharGenGUIMessage.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

namespace Registration {
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
class GUISystem : public GUI::GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public GUI::DragonAgeGUISystem {
public:
    void RegisterHandler_ShowCharGenGUIMessage();
    static Messages::ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowCharGenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage> CharGenHandler;
template<> inline CharGenHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Method)(const GUI::ShowCharGenGUIMessage&);
    Method method = &GUI::DragonAgeGUISystem::HandleMessage;
    *reinterpret_cast<Method*>(&handlerFn) = method;
}
// FUNCTION: 0x0060D0C0
void Registration::DragonAgeGUISystem::RegisterHandler_ShowCharGenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
        GUI::ShowCharGenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage> Handler;
    Handler* h = new Handler();
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0) {
        GUI::ShowCharGenGUIMessage::GetType::s_guard |= 1;
        GUI::ShowCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::ShowCharGenGUIMessage::s_classInfo, (unsigned int)h);
}




