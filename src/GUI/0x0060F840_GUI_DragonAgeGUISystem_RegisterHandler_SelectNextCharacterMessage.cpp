#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};





class MessageObserver : public MessageReceiver, public Observer {
public:
    int unk0;
};

class GameMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    int unk0;
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class SelectNextCharacterMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class IGUISystem : public SmartData::SmartObject {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};

class DragonAgeGUISystem : public GUISystem {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    void RegisterHandler_SelectNextCharacterMessage();
    bool HandleMessage_SelectNextCharacterMessage(void* message);
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

// FUNCTION: 0x0060F840
void GUI::DragonAgeGUISystem::RegisterHandler_SelectNextCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage);
    } else {
        h = 0;
    }
    if (!(SelectNextCharacterMessage::GetType::s_guard & 1)) {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1)) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard |= 1;
        if (!(GUI::GUISystem::GetClassInfo::s_guard & 1)) {
            GUI::GUISystem::GetClassInfo::s_guard |= 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &SelectNextCharacterMessage::s_classInfo, h);
}
