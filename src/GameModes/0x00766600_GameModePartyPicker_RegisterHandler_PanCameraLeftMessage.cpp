// Candidate for 0x00766600 GameModePartyPicker::RegisterHandler_PanCameraLeftMessage.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

extern ClassInfo DAT_00BF0C2C;

struct PanCameraLeftMessage {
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
    bool HandleMessage_PanCameraLeftMessage(void* msg);
    void RegisterHandler_PanCameraLeftMessage();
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

extern int DAT_00B1D1DC;

// FUNCTION: 0x00766600
void GameModePartyPicker::RegisterHandler_PanCameraLeftMessage() {
    PanCameraHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_PanCameraLeftMessage;
        PanCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PanCameraHandler* p = (PanCameraHandler*)mem;
        p->vptr = &DAT_00B1D1DC;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PanCameraLeftMessage::GetType::s_guard & 1) == 0) {
        PanCameraLeftMessage::GetType::s_guard = PanCameraLeftMessage::GetType::s_guard | 1;
        PanCameraLeftMessage::s_classInfo.parent = &DAT_00BF0C2C;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&PanCameraLeftMessage::s_classInfo, (unsigned int)h);
}
