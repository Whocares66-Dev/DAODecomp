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

struct Elem24 { int d[6];   bool operator==(const Elem24& o) const { return d[0] == o.d[0]; } bool operator<(const Elem24& o) const { return d[0] < o.d[0]; } };
#pragma inline_depth(2)
// FUNCTION: 0x00847C40 std::vector<Elem24>::_Ufill
template class std::vector<Elem24>;
