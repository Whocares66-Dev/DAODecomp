class JournalBaseA {
public:
    int unk0;
};

class JournalBaseB {
public:
    int unk0;
};

class Journal;

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};
namespace GameMessage {
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    extern ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class ClearChanterBoardMessage {
public:
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class Journal : public JournalBaseA, public JournalBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_ClearChanterBoardMessage();
    bool HandleMessage_ClearChanterBoardMessage(int message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (Journal::*f)(int)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (Journal::*fn)(int);
};
}
}

// FUNCTION: 0x006F4F30
void Journal::RegisterHandler_ClearChanterBoardMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&Journal::HandleMessage_ClearChanterBoardMessage);
    } else {
        h = 0;
    }
    if (!(ClearChanterBoardMessage::GetType::s_guard & 1)) {
        ClearChanterBoardMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = (int*)&Messages::Message::s_classInfo;
        }
        ClearChanterBoardMessage::s_classInfo.parent = (int*)&Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &ClearChanterBoardMessage::s_classInfo, h);
}
