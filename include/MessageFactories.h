#pragma once

// Free functions defined in MessageFactories.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase
namespace Messages
{
class Message;
} // namespace Messages

namespace Messages
{
Message * FromBindingText(const ::ECBase::ECString &);
} // namespace Messages
