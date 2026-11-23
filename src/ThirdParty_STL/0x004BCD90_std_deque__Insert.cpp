#include <deque>
typedef std::deque<unsigned int> D;
typedef D::const_iterator CI;
template class std::_Deque_const_iterator<unsigned int, std::allocator<unsigned int>, true>;
// FUNCTION: 0x004BCD90 std::deque<unsigned int>::_Insert
void instantiate(D& d, D::iterator where, CI first, CI last) { d._Insert(where, first, last, std::bidirectional_iterator_tag()); }
