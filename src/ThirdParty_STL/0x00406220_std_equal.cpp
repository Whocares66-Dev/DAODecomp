#include <list>
#include <algorithm>
typedef std::list<std::pair<int,int> > List;
typedef List::const_iterator First;
typedef List::_Const_iterator<false> Second;
// FUNCTION: 0x00406220 std::equal
template bool std::equal<First, Second>(First, First, Second);
