#include <deque>
#include <algorithm>
#include "Messages/PostedMessage.h"
namespace Messages {
struct Message { virtual void f0(); virtual Message* Clone(); virtual void f2(); virtual void f3(); virtual void Destroy(int); };
}
// The verified class has no assignment member; preserve owning assignment here.
__forceinline void AssignPostedMessage(Messages::PostedMessage& dst, const Messages::PostedMessage& src) {
    if (&dst != &src) {
        if (dst.unk4) ((Messages::Message*)dst.unk4)->Destroy(1);
        dst.unk0 = src.unk0;
        PostedObject* p = (PostedObject*)src.unk4;
        dst.unk4 = p ? p->Slot1() : 0;
    }
}
typedef std::_Deque_iterator<Messages::PostedMessage, std::allocator<Messages::PostedMessage>, false> Iter;
// FUNCTION: 0x004D8130 std::_Copy_opt<std::_Deque_iterator<Messages::PostedMessage>>
template<> Iter std::_Copy_opt(Iter first, Iter last, Iter dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) {
    for (; first != last; ++dest, ++first)
        AssignPostedMessage(*dest, *first);
    return dest;
}
