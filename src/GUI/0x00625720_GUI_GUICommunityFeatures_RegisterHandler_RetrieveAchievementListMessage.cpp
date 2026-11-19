// Candidate for 0x00625720 GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementListMessage

void* __cdecl operator new(unsigned int size);

namespace Messages {
class MessageReceiver {
public:
    int unkR;
};
class Observer {
public:
    int unkO;
};
class Message {
public:
    static struct {
        int id;
        void* parent;
    } s_classInfo;
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* GetClassInfo();
};

class __multiple_inheritance GUICommunityFeatures : public GUIScene {
public:
    static struct {
        int id;
        void* parent;
    } s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_RetrieveAchievementListMessage(void* message);
    void RegisterHandler_RetrieveAchievementListMessage();
};
}

class RetrieveAchievementListMessage {
public:
    static struct {
        int id;
        void* parent;
    } s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle();
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (GUI::GUICommunityFeatures::*fn)(void*);
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn(f) {}
};
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

// FUNCTION: 0x00625720
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementListMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage);
    if ((RetrieveAchievementListMessage::GetType::s_guard & 1) == 0) {
        RetrieveAchievementListMessage::GetType::s_guard |= 1;
        RetrieveAchievementListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUICommunityFeatures::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUICommunityFeatures::s_classInfo,
                                       &RetrieveAchievementListMessage::s_classInfo, h);
}
