// Candidate for 0x00513180 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// The registry header also carries an unrelated Messages facade.
#define Messages MessageRegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
struct ClassNode {
    int unk0;
    ClassNode* parent;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;   // 0x00BF0C2C
};
class GameMessage {
public:
    static ClassNode s_classInfo;   // 0x00BF0C34
};
}

namespace GUI {
    class ScaleformManager;
}

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x204];
    bool HandleMessage_GUICursorMiddleButtonDownMessage(int message);
    void RegisterHandler_GUICursorMiddleButtonDownMessage();
};

// Stand-in for Messages::Private::MemberFunctionMessageHandler<...>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (ScaleformManager::*fn)(int);
    MemberFunctionMessageHandler(bool (ScaleformManager::*f)(int)) : fn(f) {}
};
}

extern unsigned int DAT_00C31374; // GUICursorMiddleButtonDownMessage::GetType::s_guard
extern unsigned int DAT_00C1D264; // Messages::GameMessage::GetType::s_guard
extern unsigned int DAT_00C3139C; // GUI::ScaleformManager::GetClassInfo::s_guard
extern ClassNode DAT_00BF620C;    // GUICursorMiddleButtonDownMessage::s_classInfo
extern ClassNode DAT_00BF64EC;    // GUI::ScaleformManager::s_classInfo

void* operator_new(unsigned int size);

// FUNCTION: 0x00513180
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage() {
    GUI::MemberFunctionMessageHandler* h =
        new GUI::MemberFunctionMessageHandler(&GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage);
    if (!(DAT_00C31374 & 1)) {
        DAT_00C31374 |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DAT_00BF620C.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(DAT_00C3139C & 1)) {
        DAT_00C3139C |= 1;
        DAT_00BF64EC.parent = reinterpret_cast<ClassNode*>(&Messages::MessageReceiver::s_classInfo);
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&DAT_00BF64EC),
        reinterpret_cast<unsigned int*>(&DAT_00BF620C), reinterpret_cast<unsigned int>(h));
}
