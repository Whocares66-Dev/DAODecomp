// Candidate for 0x007172A0 GUI::GUIBookback::RegisterHandler_ShowBookContentsMessage.
#include <new>
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)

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
    bool HandleMessage_ShowBookContentsMessage(void* message);
    void RegisterHandler_ShowBookContentsMessage();
};
}

namespace Messages {
class Message {
public:
    static ClassInfoRec s_classInfo;
};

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

class ShowBookContentsMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfoRec s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassInfoRec* cls, ClassInfoRec* msg, void* handler);
};

// FUNCTION: 0x007172A0
void GUI::GUIBookback::RegisterHandler_ShowBookContentsMessage()
{
    MessageRegistry* reg = (MessageRegistry*)(void*)this;
    Messages::MemberFunctionMessageHandler* h =
        new Messages::MemberFunctionMessageHandler(&GUI::GUIBookback::HandleMessage_ShowBookContentsMessage);
    if (!(ShowBookContentsMessage::GetType::s_guard & 1)) {
        ShowBookContentsMessage::GetType::s_guard |= 1;
        ShowBookContentsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIBookback::GetClassInfo::s_guard & 1)) {
        GUI::GUIBookback::GetClassInfo::s_guard |= 1;
        GUI::GUIBookback::s_classInfo.parent = (ClassInfoRec*)GUI::GUIScene::GetClassInfo();
    }
    reg->Register(&GUI::GUIBookback::s_classInfo, &ShowBookContentsMessage::s_classInfo, h);
}
