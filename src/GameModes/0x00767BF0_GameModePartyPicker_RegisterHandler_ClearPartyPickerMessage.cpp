#include "ClearPartyPickerMessage.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {


}



#include "GameMode.h"

class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct StaticClassInfo {
        static int s_guard;
    };
    bool HandleMessage_ClearPartyPickerMessage(void* msg);
    void RegisterHandler_ClearPartyPickerMessage();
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

extern int DAT_00B1D200;

// FUNCTION: 0x00767BF0
void GameModePartyPicker::RegisterHandler_ClearPartyPickerMessage() {
    PanCameraHandler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_ClearPartyPickerMessage;
        PanCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PanCameraHandler* p = (PanCameraHandler*)mem;
        p->vptr = &DAT_00B1D200;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePartyPicker::StaticClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::StaticClassInfo::s_guard = GameModePartyPicker::StaticClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&ClearPartyPickerMessage::s_classInfo, (unsigned int)h);
}
