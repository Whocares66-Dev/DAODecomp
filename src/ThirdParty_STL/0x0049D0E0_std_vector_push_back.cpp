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

struct PRCItem { int d[8];   bool operator==(const PRCItem& o) const { return d[0] == o.d[0]; } bool operator<(const PRCItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0049D0E0 std::vector<PRCItem>::push_back
template class std::vector<PRCItem >;
