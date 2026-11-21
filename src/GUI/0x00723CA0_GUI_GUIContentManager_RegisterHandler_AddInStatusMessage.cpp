#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassNode {
    int unk0;
    void* parent;
};

namespace Messages {


class Message {
public:
    static ClassNode s_classInfo;
};
}

class AddInStatusMessage {
public:
    static ClassNode s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

// Two bases: a multiple-inheritance class, so a pointer to its member function is 8 bytes.
class GUIContentManager : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_AddInStatusMessage(int param_1);
    void RegisterHandler_AddInStatusMessage();
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle() = 0;
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual void Handle();
    bool (GUI::GUIContentManager::*fn)(int);
    MemberFunctionMessageHandler(bool (GUI::GUIContentManager::*f)(int)) {
        fn = f;
    }
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* a, ClassNode* b, void* handler);
};

ClassNode Messages::Message::s_classInfo;
ClassNode AddInStatusMessage::s_classInfo;
ClassNode GUI::GUIContentManager::s_classInfo;
int AddInStatusMessage::GetType::s_guard;
int GUI::GUIContentManager::GetClassInfo::s_guard;

// FUNCTION: 0x00723CA0
void GUI::GUIContentManager::RegisterHandler_AddInStatusMessage()
{
    void* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIContentManager::HandleMessage_AddInStatusMessage);
    if ((AddInStatusMessage::GetType::s_guard & 1) == 0) {
        AddInStatusMessage::GetType::s_guard = AddInStatusMessage::GetType::s_guard | 1;
        AddInStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIContentManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIContentManager::GetClassInfo::s_guard = GUI::GUIContentManager::GetClassInfo::s_guard | 1;
        GUI::GUIContentManager::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* self = (MessageRegistry*)this;
    self->Register(&GUI::GUIContentManager::s_classInfo, &AddInStatusMessage::s_classInfo, h);
}
