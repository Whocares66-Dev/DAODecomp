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
    SelectResponseHandler;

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

// FUNCTION: 0x0068D260
bool ConversationData::HandleMessage_SelectResponseMessage(const SelectResponseMessage &message)
{
    return owner->HandleMessage_SelectResponseMessage(message);
}

// FUNCTION: 0x0068EE70 ConversationData::~ConversationData
void EmitConversationDataDestructor(ConversationData *object)
{
    object->ConversationData::~ConversationData();
}

// FUNCTION: 0x0068FF10
ConversationData::ConversationData(GameModeDialog *ownerDialog)
    : npcLine(ECBase::ECString()), picture(ECBase::ECString()), responses(ECBase::ECDynArray<Response *>(0)),
      responsesReady(false), hasVO(false)
{
    owner = ownerDialog;
    AddNamedMember(L"NPCLine", &npcLine);
    AddNamedMember(L"Responses", &responses);
    AddNamedMember(L"ResponsesReady", &responsesReady);
    AddNamedMember(L"Picture", &picture);
    AddNamedMember(L"HasVO", &hasVO);
    SmartData::TokenManager::Get()->RegisterToken(L"Conversation", this);
}

// FUNCTION: 0x006902A0
DAO_IMPLEMENT_CLASS_INFO(ConversationData, SmartData::SmartObject::StaticClassInfo())

// FUNCTION: 0x00690300
Messages::ClassInfo *ConversationData::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00690310
void ConversationData::RegisterHandler_SelectResponseMessage()
{
    SelectResponseHandler *handler = (SelectResponseHandler *)::operator new(sizeof(SelectResponseHandler));
    if (handler)
    {
        handler->SelectResponseHandler::MemberFunctionMessageHandler();
        typedef bool (ConversationData::*Callback)(const SelectResponseMessage &);
        *reinterpret_cast<Callback *>(&handler->handlerFn) = &ConversationData::HandleMessage_SelectResponseMessage;
    }
    else
    {
        handler = 0;
    }
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0)
    {
        SelectResponseMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&SelectResponseMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00690390
void ConversationData::RegisterMessageHandlers()
{
    ConversationData *self = (ConversationData *)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
}

// FUNCTION: 0x006903F0
ConversationData::ConversationData(const ConversationData &src)
    : SmartObject(), npcLine(src.npcLine), picture(ECBase::ECString()), responses(src.responses),
      responsesReady(src.responsesReady), hasVO(src.hasVO)
{
    owner = src.owner;
    AddNamedMember(L"NPCLine", &npcLine);
    AddNamedMember(L"Responses", &responses);
    AddNamedMember(L"ResponsesReady", &responsesReady);
    AddNamedMember(L"HasVO", &hasVO);
}

// FUNCTION: 0x00690670
void ConversationData::AddResponse(const ECBase::ECString &text, int icon)
{
    responses.GetValueAddress()->push_back(new Response(text, icon));
}

// FUNCTION: 0x00690700
void ConversationData::ClearResponses()
{
    responses.GetValueAddress()->DestroyAll(0);
    responsesReady.Set(false);
}

// FUNCTION: 0x006907A0
SmartData::SmartObject *ConversationData::Clone()
{
    return new ConversationData(*this);
}
