#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace GUI { class ScaleformManager; }
extern int DAT_00C3139C;

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};


namespace Private {
class MemberFunctionMessageHandler;
}
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class ScaleformManager {
public:
    char pad0[0x204];
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    void RegisterHandler_StopMovieMessage();
    bool HandleMessage_StopMovieMessage(int message);
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfoInline() {
        if ((DAT_00C3139C & 1) == 0) {
            DAT_00C3139C = DAT_00C3139C | 1;
            s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode ScaleformManager::s_classInfo;
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::ScaleformManager::*f)(int)) : fn_(f) {}
    virtual void Handle(void* message);
    bool (GUI::ScaleformManager::*fn_)(int);
};
}
}

class StopMovieMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode StopMovieMessage::s_classInfo;

// FUNCTION: 0x005122A0
void GUI::ScaleformManager::RegisterHandler_StopMovieMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::ScaleformManager::HandleMessage_StopMovieMessage);
    StopMovieMessage::GetType();
    GetClassInfoInline();
    ((MessageRegistry*)this)->Register(&GUI::ScaleformManager::s_classInfo, &StopMovieMessage::s_classInfo, h);
}
