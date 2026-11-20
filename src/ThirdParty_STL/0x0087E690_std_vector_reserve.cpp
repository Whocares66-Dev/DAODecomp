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

struct Elem2 { char x[2];   bool operator==(const Elem2& o) const { return x[0] == o.x[0]; } bool operator<(const Elem2& o) const { return x[0] < o.x[0]; } }; 
// FUNCTION: 0x0087E690 std::vector<Elem2>::reserve
template class std::vector<Elem2 >;
