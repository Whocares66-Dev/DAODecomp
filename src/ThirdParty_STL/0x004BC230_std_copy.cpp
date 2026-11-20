#include <deque>
#include <algorithm>
namespace Messages { struct PostedMessage { int value; }; }
// Copies a range of posted messages through deque iterators.
// FUNCTION: 0x004BC230 std::_Copy_opt
std::deque<Messages::PostedMessage>::iterator test(std::deque<Messages::PostedMessage>::iterator a, std::deque<Messages::PostedMessage>::iterator b, std::deque<Messages::PostedMessage>::iterator c) { return std::copy(a, b, c); }
