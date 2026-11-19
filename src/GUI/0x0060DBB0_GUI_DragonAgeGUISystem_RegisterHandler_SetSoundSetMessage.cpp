// Candidate for 0x0060DBB0 GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage.

#pragma pointers_to_members(multiple_inheritance)

struct ClassNode {
    int unk0;
    void* parent;
};

void* operator_new(unsigned int size);

class SoundSetMessage;

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};
class GameMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class SetSoundSetMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            Messages::GameMessage::GetType();
            s_classInfo.parent = &Messages::GameMessage::s_classInfo;
        }
        return &s_classInfo;
    }
};

namespace GUI {
class GUISystem {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
}

class StubSecondBase {
public:
    int unkB;
};

namespace GUI {
class DragonAgeGUISystem : public GUISystem, public StubSecondBase {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_SetSoundSetMessage(::SoundSetMessage* msg);
    void RegisterHandler_SetSoundSetMessage();
    __forceinline static ClassNode* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(::SoundSetMessage*)) : fn(f) {}
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn)(::SoundSetMessage*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* dagui, ClassNode* soundSet, Messages::Private::MemberFunctionMessageHandler* handler);
};

// FUNCTION: 0x0060DBB0
void GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage);
    SetSoundSetMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &SetSoundSetMessage::s_classInfo, h);
}
