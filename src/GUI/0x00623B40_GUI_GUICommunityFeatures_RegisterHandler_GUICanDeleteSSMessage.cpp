// Candidate for 0x00623B40 GUI::GUICommunityFeatures::RegisterHandler_GUICanDeleteSSMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class ObserverBase {
public:
    virtual ~ObserverBase() {}
    int unkObs;
};

class GUICommunityFeatures : public GUIScene, public ObserverBase {
public:
    static ClassInfo s_classInfo;
    bool HandleMessage_GUICanDeleteSSMessage(void* message);
    void RegisterHandler_GUICanDeleteSSMessage();
};
}

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn_(f) {}
    int pad4;
    bool (GUI::GUICommunityFeatures::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* community, ClassInfo* msg, Messages::Private::MemberFunctionMessageHandler* handler);
};

class GUICanDeleteSSMessage {
public:
    static ClassInfo s_classInfo;
};

extern int DAT_00c33ff8;
extern int DAT_00c34064;

// FUNCTION: 0x00623B40
void GUI::GUICommunityFeatures::RegisterHandler_GUICanDeleteSSMessage() {
    Messages::Private::MemberFunctionMessageHandler* p =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (p) {
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage);
        h = p;
    } else {
        h = 0;
    }
    if ((DAT_00c33ff8 & 1) == 0) {
        DAT_00c33ff8 |= 1;
        GUICanDeleteSSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c34064 & 1) == 0) {
        DAT_00c34064 |= 1;
        GUI::GUICommunityFeatures::s_classInfo.parent = (ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &GUICanDeleteSSMessage::s_classInfo, h);
}
