void* __cdecl operator_new(unsigned int size);

struct ClassInfoNode {
    int unk0;
    void* parent;
};

namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual ~Observer() {}
    int observed[4];
};

class Message {
public:
    static ClassInfoNode s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassInfoNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};
}

class FadeCompleteMessage : public Messages::GameMessage {
public:
    static ClassInfoNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIFadeToBlackLoading : public GUI::GUIScene, public Messages::Observer {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_FadeCompleteMessage(int message);
    void RegisterHandler_FadeCompleteMessage();
};
}

namespace Messages {
namespace Private {
struct MemberFnRaw {
    void* code;
    int adj;
};

class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(MemberFnRaw f) { handler = f; }
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;
    MemberFnRaw handler;
};
}
}

GUI::GUIFadeToBlackLoading::ClassNode GUI::GUIFadeToBlackLoading::s_classInfo;
unsigned GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard;

__forceinline Messages::Private::MemberFnRaw HandleAddress_FadeCompleteMessage()
{
    bool (GUI::GUIFadeToBlackLoading::*mp)(int) = &GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage;
    return *(Messages::Private::MemberFnRaw*)&mp;
}

// FUNCTION: 0x007287C0
void GUI::GUIFadeToBlackLoading::RegisterHandler_FadeCompleteMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(HandleAddress_FadeCompleteMessage());
    if ((FadeCompleteMessage::GetType::s_guard & 1) == 0) {
        FadeCompleteMessage::GetType::s_guard = FadeCompleteMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FadeCompleteMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard = GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard | 1;
        GUI::GUIFadeToBlackLoading::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIFadeToBlackLoading::s_classInfo, &FadeCompleteMessage::s_classInfo, h);
}
