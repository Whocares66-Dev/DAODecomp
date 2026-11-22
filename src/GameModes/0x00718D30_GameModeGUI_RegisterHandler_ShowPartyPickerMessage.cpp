// Candidate for 0x00718D30 GameModeGUI::RegisterHandler_ShowPartyPickerMessage.

// The registry exposes a legacy sender class with the same name as the namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class ShowPartyPickerMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Registration {
class GameMode : public ::GameMode {
public:
    static void* StaticClassInfo();
    bool HandleMessage_ShowPartyPickerMessage(void* message);
};

class GameModeGUI : public GameMode {
public:
    GameModeGUI(const GameModeGUI& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModeGUI();
    void RegisterHandler_ShowPartyPickerMessage();
    char pad0[0x84 - 4];
    int field84;
    int field88;
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00718D30
void GameModeGUI::RegisterHandler_ShowPartyPickerMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<::GameModeGUI, ShowPartyPickerMessage, &::GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameMode::*pm)(void*) = &GameMode::HandleMessage_ShowPartyPickerMessage;
        struct MemberPointer {
            bool (Messages::Private::Target::*function)(void*);
            int adjustment;
        } value;
        value.function = *reinterpret_cast<bool (Messages::Private::Target::**)(void*)>(&pm);
        value.adjustment = 0;
        *reinterpret_cast<MemberPointer*>(&p->handlerFn) = value;
        h = p;
    } else {
        h = 0;
    }
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ShowPartyPickerMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard |= 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeGUI::s_classInfo, (unsigned int*)&ShowPartyPickerMessage::s_classInfo, (unsigned int)h);
}
}
