void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* where) { return where; }

namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_StoreChangedMessage(void* msg);
    void RegisterHandler_StoreChangedMessage();
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class StoreChangedMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

#pragma pointers_to_members(multiple_inheritance)
namespace Messages {
namespace Private {
template <class C, bool (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    virtual bool Handle(void* msg);
    bool (C::*fn)(void*);
};
}
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, &GUI::GUIStore::HandleMessage_StoreChangedMessage> StoreChangedHandler;

// FUNCTION: 0x00729BC0
void GUI::GUIStore::RegisterHandler_StoreChangedMessage()
{
    StoreChangedHandler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        h = new (p) StoreChangedHandler();
    } else {
        h = 0;
    }
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0) {
        StoreChangedMessage::GetType::s_guard = StoreChangedMessage::GetType::s_guard | 1;
        StoreChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIStore::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIStore::GetClassInfo::s_guard = GUI::GUIStore::GetClassInfo::s_guard | 1;
        GUI::GUIStore::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIStore::s_classInfo, &StoreChangedMessage::s_classInfo, h);
}
