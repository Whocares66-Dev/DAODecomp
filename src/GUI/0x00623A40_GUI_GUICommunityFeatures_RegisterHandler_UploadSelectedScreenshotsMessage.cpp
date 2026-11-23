// Candidate for 0x00623A40 GUI::GUICommunityFeatures::RegisterHandler_UploadSelectedScreenshotsMessage

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "UploadSelectedScreenshotsMessage.h"  // verified class header (tools/adopt.py)
// The shared declaration supplies the callback overloads used by the handler.
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* cls, void* handler);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

class GUICommunityFeatures : public Messages::MessageReceiver, public Messages::Observer {
public:
    void RegisterHandler_UploadSelectedScreenshotsMessage();
    bool HandleMessage_UploadSelectedScreenshotsMessage(const UploadSelectedScreenshotsMessage& message);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UploadSelectedScreenshotsMessage, &GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage> UploadSelectedScreenshotsHandler;

template<> inline UploadSelectedScreenshotsHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const UploadSelectedScreenshotsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage;
}

// FUNCTION: 0x00623A40
void GUI::GUICommunityFeatures::RegisterHandler_UploadSelectedScreenshotsMessage()
{
    UploadSelectedScreenshotsHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        ((UploadSelectedScreenshotsHandler*)mem)->UploadSelectedScreenshotsHandler::MemberFunctionMessageHandler();
        h = (UploadSelectedScreenshotsHandler*)mem;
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
