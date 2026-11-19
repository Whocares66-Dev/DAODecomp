// Candidate for 0x00512F40 GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage.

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

class GUICursorLeftButtonUpMessage {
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
    bool HandleMessage_GUICursorLeftButtonUpMessage(int message);
    void RegisterHandler_GUICursorLeftButtonUpMessage();
};
}

extern int DAT_00C3136C;
extern int DAT_00C1D264;
extern int DAT_00C3139C;

// FUNCTION: 0x00512F40
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(int);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage;
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(8);
    if (h) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(*(void**)&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C3136C & 1) == 0) {
        DAT_00C3136C |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C |= 1;
        GUI::ScaleformManager::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::ScaleformManager::s_classInfo, &GUICursorLeftButtonUpMessage::s_classInfo, h);
}
