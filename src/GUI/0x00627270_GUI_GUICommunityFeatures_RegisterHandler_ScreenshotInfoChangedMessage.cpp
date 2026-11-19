// Candidate for 0x00627270 GUI::GUICommunityFeatures::RegisterHandler_ScreenshotInfoChangedMessage

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

class GUICommunityFeatures : public StubBaseA, public StubBaseB {
public:
    static struct {
        int id;
        void* parent;
    } s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_ScreenshotInfoChangedMessage(void* message);
    void RegisterHandler_ScreenshotInfoChangedMessage();
};

class GUIScene {
public:
    static void* GetClassInfo();
};
}

namespace Messages {
class ClassInfo {
public:
    int unk0;
    void* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUICommunityFeatures::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* classInfo, void* msgClassInfo, void* handler);
};

class ScreenshotInfoChangedMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00627270
void GUI::GUICommunityFeatures::RegisterHandler_ScreenshotInfoChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = 0;
    void* mem = operator_new(0x10);
    if (mem) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage);
    } else {
        h = 0;
    }
    if ((ScreenshotInfoChangedMessage::GetType::s_guard & 1) == 0) {
        ScreenshotInfoChangedMessage::GetType::s_guard |= 1;
        ScreenshotInfoChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUICommunityFeatures::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUICommunityFeatures::s_classInfo, &ScreenshotInfoChangedMessage::s_classInfo, h);
}
