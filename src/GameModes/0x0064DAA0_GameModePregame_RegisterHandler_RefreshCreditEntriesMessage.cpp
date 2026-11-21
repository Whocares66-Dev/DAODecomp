// Candidate for 0x0064DAA0 GameModePregame::RegisterHandler_RefreshCreditEntriesMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};
class GameMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};


class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle();
};
template<class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual void Handle();
    bool (T::*fn)(const M&);
};
}
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    virtual ~SmartObject();
};
}

class RefreshCreditEntriesMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

void* operator_new(unsigned int size);

class GameMode : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
};

class GameModePregame : public GameMode {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
    bool HandleMessage_RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage& msg);
    void RegisterHandler_RefreshCreditEntriesMessage();
};

class MessageRegistry {
public:
    void Register(void* owner, void* msgClass, void* handler);
};

GameModePregame::ClassNode GameModePregame::s_classInfo;
RefreshCreditEntriesMessage::ClassNode RefreshCreditEntriesMessage::s_classInfo;
Messages::GameMessage::ClassNode Messages::GameMessage::s_classInfo;
Messages::Message::ClassNode Messages::Message::s_classInfo;
unsigned RefreshCreditEntriesMessage::GetType::s_guard;
unsigned Messages::GameMessage::GetType::s_guard;
unsigned GameModePregame::GetClassInfo::s_guard;

// FUNCTION: 0x0064DAA0
void GameModePregame::RegisterHandler_RefreshCreditEntriesMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage_RefreshCreditEntriesMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage_RefreshCreditEntriesMessage>();
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0) {
        RefreshCreditEntriesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshCreditEntriesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePregame::GetClassInfo::s_guard & 1) == 0) {
        GameModePregame::GetClassInfo::s_guard |= 1;
        GameModePregame::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&GameModePregame::s_classInfo, &RefreshCreditEntriesMessage::s_classInfo, h);
}
