// Candidate for 0x00630B00 std::_Distance2<std::_Tree::iterator,unsigned int>.
// The input_iterator_tag overload of VC8's xutility: for (; _First != _Last; ++_First) ++_Off;
#include <map>
#include <xutility>

// FUNCTION: 0x00630B00 std::_Distance2<std::_Tree::iterator,unsigned int>
template void std::_Distance2<std::map<int, int>::iterator, unsigned int>(std::map<int, int>::iterator, std::map<int, int>::iterator, unsigned int&, std::input_iterator_tag);
