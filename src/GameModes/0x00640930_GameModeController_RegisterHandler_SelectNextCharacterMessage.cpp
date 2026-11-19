struct ClassInfoRecord {
    int classId;
    ClassInfoRecord* parent;
};

void* operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(void* classInfo, void* messageClassInfo, void* handler);
};

class GameModeBaseA {
public:
    virtual ~GameModeBaseA();
    int padA[3];
};

class GameModeBaseB {
public:
    virtual ~GameModeBaseB();
    int padB[3];
};

class GameModeController : public GameModeBaseA, public GameModeBaseB {
public:
    char pad0[0xd8 - 0x20];
    bool HandleMessage_SelectNextCharacterMessage(void* msg);
    void RegisterHandler_SelectNextCharacterMessage();
    static void* StaticClassInfo();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GameModeController::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (GameModeController::*fn)(void*);
};
}
class Message {
public:
    static ClassInfoRecord s_classInfo;
};
class GameMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class SelectNextCharacterMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x00640930
void GameModeController::RegisterHandler_SelectNextCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GameModeController::HandleMessage_SelectNextCharacterMessage);
    } else {
        h = 0;
    }
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &SelectNextCharacterMessage::s_classInfo, h);
}
