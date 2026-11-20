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

struct Elem32 { std::wstring w; int d[1];  ~Elem32(); bool operator==(const Elem32& o) const { return d[0] == o.d[0]; } bool operator<(const Elem32& o) const { return d[0] < o.d[0]; } }; Elem32::~Elem32() {}
// FUNCTION: 0x00481A10 std::vector<Elem32>::erase
template class std::vector<Elem32 >;
