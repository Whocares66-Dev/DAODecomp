#pragma once
#include "Messages/Message.h"

namespace Messages
{

// The game-side message base (typeinfo 0x00BF0BE8): no virtuals or data of its
// own, implicit constructors. Its ClassInfo is linked to Message's by the inline
// StaticClassInfo() that every subclass's GetType/InitType expands; the guard
// word of that function's local static is 0x00C1D264 (the library's
// Messages::GameMessage::GetType::s_guard).
class GameMessage : public Message
{
  public:
    DAO_DECLARE_CLASS_INFO_FORCED(Message::StaticClassInfo()) // s_classInfo 0x00BF0C34
};

} // namespace Messages
