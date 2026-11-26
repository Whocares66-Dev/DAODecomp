#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "ClearAchievementStatusMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ClearAchievementStatusMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::ClearAchievementStatusMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage;
}

// FUNCTION: 0x006221D0
void GUI::GUICommunityFeatures::RegisterHandler_ClearAchievementStatusMessage()
{
    Handler* h = new Handler;
    if ((ClearAchievementStatusMessage::GetType::s_guard & 1) == 0) {
        ClearAchievementStatusMessage::GetType::s_guard |= 1;
        ClearAchievementStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ClearAchievementStatusMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
