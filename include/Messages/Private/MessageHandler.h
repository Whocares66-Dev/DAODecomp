#pragma once

namespace Messages
{
class Message;
class MessageReceiver;
namespace Private
{
// What the message registry holds per receiver class and message class. The handler template
// (MemberFunctionMessageHandler.h) stores the member to call at the receiver's own member-pointer size.
class MessageHandler
{
  public:
    MessageHandler()
    {
    }
    virtual ~MessageHandler()
    {
    }
    virtual bool Handle(MessageReceiver *receiver, const Message *message) = 0;
};
} // namespace Private
} // namespace Messages
