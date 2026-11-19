#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct T16 { int d[4];   bool operator==(const T16& o) const { return d[0] == o.d[0]; } bool operator<(const T16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00640B10 std::vector<T16>::_Ufill
template class std::vector<T16 >;
