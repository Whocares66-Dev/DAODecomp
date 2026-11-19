class ClassNode {
public:
    int unk0;
    void* parent;
    int pad[6];
};

class MessageRegistry {
public:
    void Register(void* classInfo, void* msgClassInfo, void* handler);
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage {
public:
    struct GetType { static unsigned s_guard; };
    static ClassNode s_classInfo;
};
}

class CharGenSelectNameMessage {
public:
    struct GetType { static unsigned s_guard; };
    static ClassNode s_classInfo;
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGen;

class GUICharGenBase {
public:
    virtual ~GUICharGenBase();
    struct GetClassInfo { static unsigned s_guard; };
    static ClassNode s_classInfo;
};

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged() = 0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    virtual ~GUICharGen();
    virtual void OnPaperdollChanged();
    struct GetClassInfo { static unsigned s_guard; };
    static ClassNode s_classInfo;
    void HandleMessage_CharGenSelectNameMessage(void* msg);
    void RegisterHandler_CharGenSelectNameMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    void (GUI::GUICharGen::*fn)(void*);
    MemberFunctionMessageHandler(void (GUI::GUICharGen::*f)(void*)) : fn(f) {}
};
}
}

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737DE0
void GUI::GUICharGen::RegisterHandler_CharGenSelectNameMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage);
    } else {
        h = 0;
    }
    if (!(CharGenSelectNameMessage::GetType::s_guard & 1)) {
        CharGenSelectNameMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectNameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUI::GUICharGen::GetClassInfo::s_guard & 1)) {
        GUI::GUICharGen::GetClassInfo::s_guard |= 1;
        if (!(GUI::GUICharGenBase::GetClassInfo::s_guard & 1)) {
            GUI::GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUI::GUICharGenBase::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        GUI::GUICharGen::s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenSelectNameMessage::s_classInfo, h);
}
