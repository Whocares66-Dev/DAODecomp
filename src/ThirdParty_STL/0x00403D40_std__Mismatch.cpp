#include <list>
#include <algorithm>
typedef std::list<std::pair<int,int> > List;
typedef List::_Const_iterator<false> First;
typedef List::const_iterator Second;
// FUNCTION: 0x00403D40 std::_Mismatch
template std::pair<First, Second> std::_Mismatch(First, First, Second, std::bidirectional_iterator_tag, std::_Range_checked_iterator_tag);
