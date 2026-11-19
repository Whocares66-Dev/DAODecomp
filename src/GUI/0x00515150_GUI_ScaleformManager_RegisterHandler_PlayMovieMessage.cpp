// Candidate for 0x00515150 GUI::ScaleformManager::RegisterHandler_PlayMovieMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class MessageReceiver {
public:
    static ClassInfo s_classInfo;
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(void* f) : fn(f) {}
    void* fn;
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* scaleformInfo, ClassInfo* playMovieInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class PlayMovieMessage {
public:
    static ClassInfo s_classInfo;
};

namespace GUI {
class ScaleformManager {
public:
    static ClassInfo s_classInfo;
    char pad0[0x204];
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    bool HandleMessage_PlayMovieMessage(int message);
    void RegisterHandler_PlayMovieMessage();
};
}

extern int DAT_00c31394;
extern int DAT_00c3139c;

// FUNCTION: 0x00515150
void GUI::ScaleformManager::RegisterHandler_PlayMovieMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(int);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_PlayMovieMessage;
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(8);
    if (h) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(*(void**)&fp);
    } else {
        h = 0;
    }
    if ((DAT_00c31394 & 1) == 0) {
        DAT_00c31394 |= 1;
        PlayMovieMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c3139c & 1) == 0) {
        DAT_00c3139c |= 1;
        GUI::ScaleformManager::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::ScaleformManager::s_classInfo, &PlayMovieMessage::s_classInfo, h);
}
