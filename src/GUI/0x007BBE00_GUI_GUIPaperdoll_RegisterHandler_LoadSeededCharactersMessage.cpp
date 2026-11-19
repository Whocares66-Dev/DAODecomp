struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

struct MemFnPtr {
    void* f;
    int adj;
};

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
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler(MemFnPtr p) : fn(p) {}
    int unk4;
    MemFnPtr fn;
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* paperdollInfo, ClassInfo* loadInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class LoadSeededCharactersMessage {
public:
    static ClassInfo s_classInfo;
};

namespace GUI {
class GUIPaperdoll {
public:
    static ClassInfo s_classInfo;
    bool HandleMessage_LoadSeededCharactersMessage(void* msg);
    void RegisterHandler_LoadSeededCharactersMessage();
};
}

extern int DAT_00c38b90;
extern int DAT_00c38b98;

// FUNCTION: 0x007BBE00
void GUI::GUIPaperdoll::RegisterHandler_LoadSeededCharactersMessage() {
    typedef bool (GUI::GUIPaperdoll::*HandlerFn)(void*);
    HandlerFn fp = &GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage;
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h) {
        MemFnPtr mp;
        mp.f = *(void**)&fp;
        mp.adj = 0;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(mp);
    } else {
        h = 0;
    }
    if ((DAT_00c38b90 & 1) == 0) {
        DAT_00c38b90 |= 1;
        LoadSeededCharactersMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c38b98 & 1) == 0) {
        DAT_00c38b98 |= 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &LoadSeededCharactersMessage::s_classInfo, h);
}
