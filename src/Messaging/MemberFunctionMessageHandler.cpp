#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OnlineFeatures.h"

namespace Messages
{
namespace Private
{
// From
// src/Messaging/0x004785A0_Messages_Private_MemberFunctionMessageHandler_Handle.cpp
// FUNCTION: 0x004785A0 Messages::Private::MemberFunctionMessageHandler<OnlineFeatures,ReConnectMessage>::Handle
template bool MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage, &OnlineFeatures::HandleMessage>::Handle(
    void *, void *);
} // namespace Private
} // namespace Messages
