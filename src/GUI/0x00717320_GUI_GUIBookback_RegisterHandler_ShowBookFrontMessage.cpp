// Candidate for 0x00717320 GUI::GUIBookback::RegisterHandler_ShowBookFrontMessage.
#include <new>
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "ShowBookFrontMessage.h"  // verified class header (tools/adopt.py)
// Isolate the registry header's legacy containers and dispatch facade.
#define std RegistryContainers
#define Messages RegistryDispatch
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#undef std

struct ClassInfoRec {
    int unk0;
    ClassInfoRec* parent;
    int unk8;
    int unkC;
};

void* __cdecl operator_new(unsigned int size);

namespace Messages {


}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* GetClassInfo();
};

class GUIBookback : public GUIScene {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static ClassInfoRec s_classInfo;
    bool HandleMessage_ShowBookFrontMessage(void* message);
    void RegisterHandler_ShowBookFrontMessage();
};
}

namespace Messages {
class MessageHandlerBase {
public:
    virtual ~MessageHandlerBase() {}
    virtual bool Handle(void* message);
};

class MemberFunctionMessageHandler : public MessageHandlerBase {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIBookback::*f)(void*)) : fn(f) {}
    int pad4;
    bool (GUI::GUIBookback::*fn)(void*);
};
}

// FUNCTION: 0x00717320
void GUI::GUIBookback::RegisterHandler_ShowBookFrontMessage()
{
    MessageRegistry* reg = (MessageRegistry*)(void*)this;
    void* p = operator_new(0x10);
    Messages::MemberFunctionMessageHandler* h;
    if (p != 0) {
        h = new (p) Messages::MemberFunctionMessageHandler(&GUI::GUIBookback::HandleMessage_ShowBookFrontMessage);
    } else {
        h = 0;
    }
    if (!(ShowBookFrontMessage::GetType::s_guard & 1)) {
        ShowBookFrontMessage::GetType::s_guard |= 1;
        ShowBookFrontMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIBookback::GetClassInfo::s_guard & 1)) {
        GUI::GUIBookback::GetClassInfo::s_guard |= 1;
        GUI::GUIBookback::s_classInfo.parent = (ClassInfoRec*)GUI::GUIScene::GetClassInfo();
    }
    reg->Register((unsigned int*)&GUI::GUIBookback::s_classInfo, (unsigned int*)&ShowBookFrontMessage::s_classInfo, (unsigned int)h);
}
