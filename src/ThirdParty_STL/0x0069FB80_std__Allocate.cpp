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

struct TintBlock { int d[47];   bool operator==(const TintBlock& o) const { return d[0] == o.d[0]; } bool operator<(const TintBlock& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0069FB80 std::_Allocate<TintBlock*>
void* g_0_0 = (void*)(TintBlock*(*)(unsigned int,TintBlock*))&std::_Allocate<TintBlock >;
