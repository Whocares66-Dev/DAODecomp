#include <deque>
#include <algorithm>
#include "Messages/PostedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {  }
// Copies a range of posted messages through deque iterators.
// FUNCTION: 0x004D8500 std::_Copy_opt
std::deque<Messages::PostedMessage>::iterator test(std::deque<Messages::PostedMessage>::iterator a, std::deque<Messages::PostedMessage>::iterator b, std::deque<Messages::PostedMessage>::iterator c) { return std::copy(a, b, c); }
