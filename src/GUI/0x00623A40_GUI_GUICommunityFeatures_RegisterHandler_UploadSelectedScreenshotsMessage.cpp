// Candidate for 0x00623A40 GUI::GUICommunityFeatures::RegisterHandler_UploadSelectedScreenshotsMessage

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
    int pad[0x10];
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* cls, void* handler);
};



}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICommunityFeatures : public Messages::MessageReceiver, public Messages::Observer {
public:
    void RegisterHandler_UploadSelectedScreenshotsMessage();
    bool HandleMessage_UploadSelectedScreenshotsMessage(void* message);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* message) = 0;
};

// stand-in for MemberFunctionMessageHandler<...>: vftable at +0, member function pointer at +8
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*fn)(void*)) : fn8(fn) {}
    virtual void Handle(void* message);
    bool (GUI::GUICommunityFeatures::*fn8)(void*);
};
}
}

struct UploadSelectedScreenshotsMessage {
    struct GetType {
        static int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};


// FUNCTION: 0x00623A40
void GUI::GUICommunityFeatures::RegisterHandler_UploadSelectedScreenshotsMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        ((Messages::Private::MemberFunctionMessageHandler*)mem)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage);
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
    } else {
        h = 0;
    }
    if ((UploadSelectedScreenshotsMessage::GetType::s_guard & 1) == 0) {
        UploadSelectedScreenshotsMessage::GetType::s_guard |= 1;
        UploadSelectedScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUI::GUICommunityFeatures::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((Messages::MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &UploadSelectedScreenshotsMessage::s_classInfo, h);
}
