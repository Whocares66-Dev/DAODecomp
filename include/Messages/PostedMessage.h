#pragma once

#include "Messages/Message.h"

namespace Messages
{
class MessageReceiver;

struct PostedMessage
{
    MessageReceiver *receiver;
    Message *message;
    PostedMessage(const PostedMessage &o)
    {
        receiver = o.receiver;
        Message *p = o.message;
        message = p ? static_cast<Message *>(p->Clone()) : 0;
    }
    // The queue entry owns its cloned message.
    ~PostedMessage()
    {
        if (message)
            delete message;
    }
    static void CopyPostedMessage(PostedMessage *volatile dst, const PostedMessage *src);
};
} // namespace Messages
