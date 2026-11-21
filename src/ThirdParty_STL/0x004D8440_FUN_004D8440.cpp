#include <deque>
#include <algorithm>
#include "Messages/PostedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {  }
typedef std::_Deque_iterator<Messages::PostedMessage, std::allocator<Messages::PostedMessage>, true> Iter;
typedef std::_Deque_iterator<Messages::PostedMessage, std::allocator<Messages::PostedMessage>, false> UncheckedIter;
// Checks the destination range and copies deque elements backward.
// FUNCTION: 0x004D8440 std::_Copy_backward_opt
template Iter std::_Copy_backward_opt(UncheckedIter, UncheckedIter, Iter, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


