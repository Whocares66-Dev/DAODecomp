#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassInfoRecord {
    int classId;
    ClassInfoRecord* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfoRecord s_classInfo;
};
class GameMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class SelectPreviousCharacterMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {


}

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Observer {
public:
};
}

class GameModeController : public SmartData::SmartObject {
public:
    char pad0[0xd8 - 0x10];
    bool HandleMessage_SelectNextCharacterMessage(void* msg);
    void RegisterHandler_GameMessage();
    void RegisterHandler_ShutDownToStartMenuMessage();
    void RegisterHandler_GUIMessage();
    void RegisterHandler_SetGameModeMessage();
    void RegisterHandler_TakeScreenshotMessage();
    void RegisterHandler_OpenConsoleMessage();
    void RegisterHandler_PauseMessage();
    void RegisterHandler_UnpauseMessage();
    void RegisterHandler_UserTogglePauseMessage();
    void RegisterHandler_SaveGameMessage();
    void RegisterHandler_LoadGameMessage();
    void RegisterHandler_SelectNextCharacterMessage();
    void RegisterHandler_SelectPreviousCharacterMessage();
    void RegisterHandler_RawInputMessage();
    void RegisterMessageHandlers();
    static void* StaticClassInfo();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GameModeController::*f)(void* msg)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GameModeController::*fn)(void* msg);
};
}
}

// FUNCTION: 0x006409B0
void GameModeController::RegisterHandler_SelectPreviousCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GameModeController::HandleMessage_SelectNextCharacterMessage);
    } else {
        h = 0;
    }
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &SelectPreviousCharacterMessage::s_classInfo, h);
}
