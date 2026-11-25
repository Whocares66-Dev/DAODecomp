// Observer and MessageRegistry publish incompatible vector facades.
#include "GUI/ShowContainerGUIMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace GUI {

class __multiple_inheritance DragonAgeGUISystem : public GUI::GUISystem, public Messages::Observer, public DragonAgeGUISystemCallbacks {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_ShowContainerGUIMessage(const ShowContainerGUIMessage& message);
    void RegisterHandler_ShowContainerGUIMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
extern int DAT_00c33358;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem,
        ShowContainerGUIMessage, &DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage> Handler;
    Handler* h;
    void* mem = ::operator new(0x10);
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
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ShowContainerGUIMessage::s_classInfo, (unsigned int)h);
}


