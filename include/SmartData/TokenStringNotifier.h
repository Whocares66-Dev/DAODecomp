#pragma once

#include "SmartData/TokenStringObserver.h"
namespace ECBase { class ECString; }

namespace Messages
{
class Message;
class MessageReceiver;
} // namespace Messages

namespace SmartData
{
class TokenStringNotifier : public TokenStringObserver
{
  public:
    TokenStringNotifier(ECBase::ECString *path, Messages::Message *message, Messages::MessageReceiver *receiver);
    TokenStringNotifier(const TokenStringNotifier &other) : TokenStringObserver(other)
    {
        notificationMessage = other.notificationMessage;
        notificationReceiver = other.notificationReceiver;
    }
    virtual ~TokenStringNotifier();
    virtual void UpdateValue();

    Messages::Message *notificationMessage;
    Messages::MessageReceiver *notificationReceiver;
};
} // namespace SmartData
