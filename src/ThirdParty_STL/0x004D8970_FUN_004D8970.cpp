#include <deque>
#include "Messages/PostedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {  }
struct Object { int pad[5]; std::deque<Messages::PostedMessage> deque; void FUN_004D8970(int); };
// Removes every deque element whose first field equals the supplied value.
// FUNCTION: 0x004D8970
void Object::FUN_004D8970(int value) {
 for (std::deque<Messages::PostedMessage>::iterator it = deque.begin(); it != deque.end();) {
  if (it->unk0 == value) { std::deque<Messages::PostedMessage>::iterator result = deque.erase(it,it+1); it = result; }
  else ++it;
 }
}

