// Observer and MessageRegistry publish incompatible vector facades.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The shared receiver declarations describe callback overloads only.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

struct ClassInfo {
    int id;
    ClassInfo* parent;
};
void* operator_new(unsigned int size);
class IGUISystem {
public:
    static ClassInfo* StaticClassIdPtr();
};
namespace GUI {
class GUISystem : public IGUISystem, public GUISystemCallbacks {
public:
    static ClassInfo s_classInfo;
};
class __multiple_inheritance DragonAgeGUISystem : public GUI::GUISystem, public Messages::Observer, public DragonAgeGUISystemCallbacks {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_ShowContainerGUIMessage(const ShowContainerGUIMessage& message);
    void RegisterHandler_ShowContainerGUIMessage();
};
class ShowContainerGUIMessage {
public:
    static ClassInfo s_classInfo;
};
}
namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
extern int DAT_00c33358;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem,
        ShowContainerGUIMessage, &DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        typedef bool (DragonAgeGUISystem::*HandlerFn)(const ShowContainerGUIMessage&);
        HandlerFn fp = &DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage;
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<HandlerFn*>(&((Handler*)mem)->handlerFn) = fp;
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if ((DAT_00c33358 & 1) == 0) {
        DAT_00c33358 |= 1;
        ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&ShowContainerGUIMessage::s_classInfo, (unsigned int)h);
}


