// Candidate for 0x00718B80 GameModeGUI::RegisterHandler_PerformAbilityMessage.

// Isolate the registry header's legacy sender class from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "PerformAbilityMessage.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

typedef Messages::ClassInfo ClassInfo;

extern int DAT_00C360C4; // PerformAbilityMessage::GetType initialization guard
extern int DAT_00C1D264; // Messages::GameMessage::GetType initialization guard

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeGUI {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_PerformAbilityMessage(void* message);
    void RegisterHandler_PerformAbilityMessage();
};

class PerformAbilityHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B171F0;

// FUNCTION: 0x00718B80
void GameModeGUI::RegisterHandler_PerformAbilityMessage() {
    PerformAbilityHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeGUI::*pm)(void*) = &GameModeGUI::HandleMessage_PerformAbilityMessage;
        PerformAbilityHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PerformAbilityHandler* p = (PerformAbilityHandler*)mem;
        p->vptr = &DAT_00B171F0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((DAT_00C360C4 & 1) == 0) {
        DAT_00C360C4 = DAT_00C360C4 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard = GameModeGUI::GetClassInfo::s_guard | 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeGUI::s_classInfo, (unsigned int*)&PerformAbilityMessage::s_classInfo, (unsigned int)h);
}
