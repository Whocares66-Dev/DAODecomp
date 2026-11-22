// Candidate for 0x00623A40 GUI::GUICommunityFeatures::RegisterHandler_UnselectAllScreenshotsMessage

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "UnselectAllScreenshotsMessage.h"  // verified class header (tools/adopt.py)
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

}

namespace GUI {
class GUICommunityFeatures : public Messages::MessageReceiver, public Messages::Observer {
public:
    void RegisterHandler_UnselectAllScreenshotsMessage();
    bool HandleMessage_UnselectAllScreenshotsMessage(const UnselectAllScreenshotsMessage& message);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UnselectAllScreenshotsMessage, &GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage> UnselectAllScreenshotsHandler;

template<> inline UnselectAllScreenshotsHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const UnselectAllScreenshotsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage;
}

// FUNCTION: 0x00623AC0
void GUI::GUICommunityFeatures::RegisterHandler_UnselectAllScreenshotsMessage()
{
    UnselectAllScreenshotsHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        ((UnselectAllScreenshotsHandler*)mem)->UnselectAllScreenshotsHandler::MemberFunctionMessageHandler();
        h = (UnselectAllScreenshotsHandler*)mem;
    } else {
        h = 0;
    }
    if ((UnselectAllScreenshotsMessage::GetType::s_guard & 1) == 0) {
        UnselectAllScreenshotsMessage::GetType::s_guard |= 1;
        UnselectAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUI::GUICommunityFeatures::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((Messages::MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &UnselectAllScreenshotsMessage::s_classInfo, h);
}
