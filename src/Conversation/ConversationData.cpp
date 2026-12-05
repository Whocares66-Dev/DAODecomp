#include "ConversationData.h"
#include "Conversation.h"
#include "GameModeDialog.h"
#include "Response.h"
#include "SelectResponseMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ConversationData::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<ConversationData, SelectResponseMessage,
                                                        &ConversationData::HandleMessage>
    ConversationSelectResponseHandler;

// FUNCTION: 0x0068CAE0
ECBase::ECString Conversation::GetResRef()
{
    return name;
}

// FUNCTION: 0x0068CBD0
void ConversationData::SetTextAndHasVO(const ECBase::ECString &text, bool value)
{
    npcLine.Set(text);
    hasVO.Set(value);
}
