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

struct Elem14 { virtual void vf() {} int d[3];  ~Elem14() {} bool operator==(const Elem14& o) const { return d[0] == o.d[0]; } bool operator<(const Elem14& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004E8550 std::vector<Elem14>::~vector
template class std::vector<Elem14 >;
