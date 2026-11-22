#include <string.h>
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "RetrieveAchievementInfoMessage.h"
#include "Messages/Private/MessageHandler.h"
// Retain the registration receiver's layout alongside the shared overload declarations.
#define GUICommunityFeatures GUICommunityFeaturesHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures

void* operator_new(unsigned int size);

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUIScene : public StubBaseA, public StubBaseB {
public:
    static void* GetClassInfo();
};
class GUICommunityFeatures : public GUIScene {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_RetrieveAchievementInfoMessage(const RetrieveAchievementInfoMessage& message);
    void RegisterHandler_RetrieveAchievementInfoMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
Messages::ClassInfo GUI::GUICommunityFeatures::s_classInfo;
Messages::ClassInfo RetrieveAchievementInfoMessage::s_classInfo;

// FUNCTION: 0x00624870
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementInfoMessage() {
    typedef bool (GUI::GUICommunityFeatures::*HandlerFn)(const RetrieveAchievementInfoMessage&);
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures,
        RetrieveAchievementInfoMessage, &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage> Handler;
    void* p = operator_new(0x10);
    Handler* h;
    if (p) {
        HandlerFn fp = &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage;
        ((Handler*)p)->Handler::MemberFunctionMessageHandler();
        memcpy(&((Handler*)p)->handlerFn, &fp, sizeof(fp));
        h = (Handler*)p;
    } else {
        h = 0;
    }
    if ((RetrieveAchievementInfoMessage::GetType::s_guard & 1) == 0) {
        RetrieveAchievementInfoMessage::GetType::s_guard |= 1;
        RetrieveAchievementInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUI::GUICommunityFeatures::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICommunityFeatures::s_classInfo,
        (unsigned int*)&RetrieveAchievementInfoMessage::s_classInfo, (unsigned int)h);
}

