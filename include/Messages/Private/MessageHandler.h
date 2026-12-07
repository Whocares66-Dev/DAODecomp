#pragma once

namespace Messages
{
namespace Private
{
// What the message registry holds per receiver class and message class. The handler template
// (MemberFunctionMessageHandler.h) stores the member to call at the receiver's own member-pointer size.
class MessageHandler
{
  public:
    MessageHandler();
    virtual ~MessageHandler()
    {
    }
    virtual bool Handle(void *receiver, void *message) = 0;
};
} // namespace Private
} // namespace Messages
