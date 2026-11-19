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

struct NxMat34 { int d[12];   bool operator==(const NxMat34& o) const { return d[0] == o.d[0]; } bool operator<(const NxMat34& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x008261F0 std::vector<NxMat34>::resize
template class std::vector<NxMat34 >;
