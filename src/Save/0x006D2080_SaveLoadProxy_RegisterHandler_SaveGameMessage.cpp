#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {


}



class MessageRegistry {
public:
    void Register(void* info, void* classInfo, void* handler);
};

namespace Messages {   }
class SaveLoadProxy : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* StaticClassInfo();
    bool HandleMessage_SaveGameMessage(int message);
    void RegisterHandler_SaveGameMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (SaveLoadProxy::*f)(int)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (SaveLoadProxy::*fn)(int);
};
}
}

// FUNCTION: 0x006D2080
void SaveLoadProxy::RegisterHandler_SaveGameMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&SaveLoadProxy::HandleMessage_SaveGameMessage);
    if ((SaveGameMessage::GetType::s_guard & 1) == 0) {
        SaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SaveGameMessage::s_classInfo, h);
}
