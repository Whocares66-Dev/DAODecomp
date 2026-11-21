#include <deque>
#include <algorithm>
namespace Messages {
struct Message { virtual void f0(); virtual Message* Clone(); virtual void f2(); virtual void f3(); virtual void Destroy(int); };
struct PostedMessage { int a; Message* b; PostedMessage& operator=(const PostedMessage& x) { if (this != &x) { if (b) b->Destroy(1); a=x.a; Message* p = x.b; b=p ? p->Clone() : 0; } return *this; } };
}
typedef std::_Deque_iterator<Messages::PostedMessage, std::allocator<Messages::PostedMessage>, false> Iter;
// FUNCTION: 0x004D8130 std::_Copy_opt<std::_Deque_iterator<Messages::PostedMessage>>
template Iter std::_Copy_opt(Iter, Iter, Iter, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
