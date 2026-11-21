#include <deque>
#include <algorithm>
namespace Messages {
struct Message { virtual void f0(); virtual Message* Clone(); virtual void f2(); virtual void f3(); virtual void Destroy(int); };
struct PostedMessage { int a; Message* b; PostedMessage& operator=(const PostedMessage& o) { if (this != &o) { if (b) b->Destroy(1); a=o.a; Message* p = o.b; b=p ? p->Clone() : 0; } return *this; } };
}
typedef std::_Deque_iterator<Messages::PostedMessage, std::allocator<Messages::PostedMessage>, false> Iter;
// FUNCTION: 0x004D8030 std::_Copy_backward_opt
template Iter std::_Copy_backward_opt(Iter, Iter, Iter, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
