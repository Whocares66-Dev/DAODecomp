#pragma once

#include "Messages/Message.h"

namespace ECBase
{
class ECString;
}

namespace Messages
{
class MessageReceiver;

struct PostedMessage
{
    MessageReceiver *receiver;
    Message *message;
    PostedMessage(MessageReceiver *r, Message *m) : receiver(r), message(m)
    {
    }
    PostedMessage(const PostedMessage &o)
    {
        receiver = o.receiver;
        Message *p = o.message;
        message = p ? static_cast<Message *>(p->Clone()) : 0;
    }
    PostedMessage &operator=(const PostedMessage &o)
    {
        if (this != &o)
        {
            delete message;
            receiver = o.receiver;
            Message *p = o.message;
            message = p ? static_cast<Message *>(p->Clone()) : 0;
        }
        return *this;
    }
    // The queue entry owns its cloned message.
    ~PostedMessage()
    {
        delete message;
    }
    static void CopyPostedMessage(PostedMessage *volatile dst, const PostedMessage *src);
};

void Post(Message *message, MessageReceiver *receiver);

// "Receiver.Path MessageName args" (0x00524BE0): the receiver the token path names and the
// message the rest of the text builds.
PostedMessage FromCallbackText(const ECBase::ECString &text);
} // namespace Messages
