struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

extern unsigned DAT_00C31390;
extern unsigned DAT_00C1D264;
extern unsigned DAT_00C3139C;

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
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
    void Register(ClassInfo* scaleformInfo, ClassInfo* msgInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class GUICursorScrollDownMessage {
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
    bool HandleMessage_GUICursorScrollDownMessage(int message);
    void RegisterHandler_GUICursorScrollDownMessage();
};
}

// FUNCTION: 0x005128D0
void GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(8);
    if (h) {
        typedef bool (GUI::ScaleformManager::*HandlerFn)(int);
        HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(*(void**)&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31390 & 1) == 0) {
        DAT_00C31390 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C |= 1;
        GUI::ScaleformManager::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::ScaleformManager::s_classInfo, &GUICursorScrollDownMessage::s_classInfo, h);
}
