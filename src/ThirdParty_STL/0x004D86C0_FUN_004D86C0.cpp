#include <deque>
#include "Messages/PostedMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
struct MessageResource {
    virtual void Slot0();
    virtual void* Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(int);
};
}

namespace std {
template<> inline void _Destroy(Messages::PostedMessage* ptr) {
    Messages::MessageResource* p = (Messages::MessageResource*)ptr->unk4;
    if (p) p->Slot4(1);
}
}
// Erases a range of posted messages from the deque.
// FUNCTION: 0x004D86C0 std::deque<Messages::PostedMessage>::erase
template std::deque<Messages::PostedMessage>::iterator
std::deque<Messages::PostedMessage>::erase(iterator, iterator);
