// Candidate for 0x00718AF0 GameModeGUI::RegisterHandler_ExitToStartMenuMessage.

#include "ExitToStartMenuMessage.h"  // verified class header (tools/adopt.py)
// The legacy send facade shares its name with the message namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {



}



class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeCharGen {
public:
    bool HandleMessage_ExitToStartMenuMessage(void* message);
};

class GameModeGUI {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    void RegisterHandler_ExitToStartMenuMessage();
};

class ExitToStartMenuHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B171E4;

// FUNCTION: 0x00718AF0
void GameModeGUI::RegisterHandler_ExitToStartMenuMessage() {
    ExitToStartMenuHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeCharGen::*pm)(void*) = &GameModeCharGen::HandleMessage_ExitToStartMenuMessage;
        ExitToStartMenuHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        ExitToStartMenuHandler* p = (ExitToStartMenuHandler*)mem;
        p->vptr = &DAT_00B171E4;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0) {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard = GameModeGUI::GetClassInfo::s_guard | 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeGUI::s_classInfo, (unsigned int*)&ExitToStartMenuMessage::s_classInfo, (unsigned int)h);
}
