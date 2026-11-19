struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
}

class MessageRegistry;

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUIScene : public StubBaseA, public StubBaseB {
public:
    static void* GetClassInfo();
};
class GUICommunityFeatures : public GUIScene {
public:
    static ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = (ClassInfo*)GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_RetrieveAchievementInfoMessage(void* message);
    void RegisterHandler_RetrieveAchievementInfoMessage();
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
    typedef bool (GUI::GUICommunityFeatures::*HandlerFn)(void*);
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
    int unk4;
    HandlerFn fn;
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* gcfInfo, ClassInfo* achInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class RetrieveAchievementInfoMessage {
public:
    static ClassInfo s_classInfo;
    __forceinline static ClassInfo* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

ClassInfo GUI::GUICommunityFeatures::s_classInfo;
ClassInfo RetrieveAchievementInfoMessage::s_classInfo;

// FUNCTION: 0x00624870
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementInfoMessage() {
    typedef bool (GUI::GUICommunityFeatures::*HandlerFn)(void*);
    void* p = operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (p) {
        HandlerFn fp = &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage;
        ((Messages::Private::MemberFunctionMessageHandler*)p)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(fp);
        h = (Messages::Private::MemberFunctionMessageHandler*)p;
    } else {
        h = 0;
    }
    RetrieveAchievementInfoMessage::GetType();
    GUI::GUICommunityFeatures::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &RetrieveAchievementInfoMessage::s_classInfo, h);
}
