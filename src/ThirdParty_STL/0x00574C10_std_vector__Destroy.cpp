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

struct Elem16 { std::vector<int> v; int d[1];   bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00574C10 std::vector<Elem16>::_Destroy
template class std::vector<Elem16 >;
