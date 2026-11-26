#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "RetrieveAchievementInfoMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementInfoMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::RetrieveAchievementInfoMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage;
}

// FUNCTION: 0x00624870
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementInfoMessage()
{
    Handler* h = new Handler;
    if ((RetrieveAchievementInfoMessage::GetType::s_guard & 1) == 0) {
        RetrieveAchievementInfoMessage::GetType::s_guard |= 1;
        RetrieveAchievementInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&RetrieveAchievementInfoMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
