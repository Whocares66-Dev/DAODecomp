#pragma once
#include "Messages/Message.h"

namespace Messages
{

// The game-side message base (typeinfo 0x00BF0BE8): no virtuals or data of its
// own, implicit constructors. Its ClassInfo is linked to Message's by an inline
// GetType that every subclass's GetType/InitType expands; the guard word of
// that inline function's local static is modelled as GetType::s_guard
// (0x00C1D264, the library's Messages::GameMessage::GetType::s_guard).
class GameMessage : public Message
{
  public:
    static ClassInfo s_classInfo; // 0x00BF0C34
    struct GetType
    {
        static unsigned int s_guard;
    };
};

} // namespace Messages
