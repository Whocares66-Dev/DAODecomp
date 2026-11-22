// Candidate for 0x00766680 GameModePartyPicker::RegisterHandler_PanCameraRightMessage.

namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
}

struct PanCameraRightMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};


class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_PanCameraRightMessage(void* msg);
    void RegisterHandler_PanCameraRightMessage();
};

class PanCameraHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1D1E8;

// FUNCTION: 0x00766680
void GameModePartyPicker::RegisterHandler_PanCameraRightMessage() {
    PanCameraHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_PanCameraRightMessage;
        PanCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PanCameraHandler* p = (PanCameraHandler*)mem;
        p->vptr = &DAT_00B1D1E8;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PanCameraRightMessage::GetType::s_guard & 1) == 0) {
        PanCameraRightMessage::GetType::s_guard = PanCameraRightMessage::GetType::s_guard | 1;
        PanCameraRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&PanCameraRightMessage::s_classInfo, (unsigned int)h);
}
