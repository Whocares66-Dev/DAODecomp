#include "Messages/Observer.h"
#include "ClearAchievementStatusMessage.h"
#include "Messages/Private/MessageHandler.h"

// The shared receiver declaration supplies the HandleMessage overload set.
#define GUICommunityFeatures GUICommunityFeaturesHandlers
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures

// Isolate the registry's legacy send facade and vector declaration.
#define Messages RegistryMessages
#define vector RegistryVector
#include "MessageRegistry.h"
#undef vector
#undef Messages

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

class GUICommunityFeatures : public GUIScene, public Messages::Observer,
                             public GUICommunityFeaturesHandlers {
public:
    bool HandleMessage_ClearAchievementStatusMessage(const ClearAchievementStatusMessage& message);
    virtual void OnNotify(void* message);
    void RegisterHandler_ClearAchievementStatusMessage();
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::GUICommunityFeatures, ClearAchievementStatusMessage,
    &GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Method)(const ClearAchievementStatusMessage&);
    *reinterpret_cast<Method*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage;
}

// FUNCTION: 0x006221D0
void GUI::GUICommunityFeatures::RegisterHandler_ClearAchievementStatusMessage()
{
    Handler* h = new Handler;
    if ((ClearAchievementStatusMessage::GetType::s_guard & 1) == 0) {
        ClearAchievementStatusMessage::GetType::s_guard |= 1;
        ClearAchievementStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ClearAchievementStatusMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
