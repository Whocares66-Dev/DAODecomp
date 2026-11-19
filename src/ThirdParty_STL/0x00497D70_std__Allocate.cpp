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

struct Offer { int d[93];   bool operator==(const Offer& o) const { return d[0] == o.d[0]; } bool operator<(const Offer& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00497D70 std::_Allocate<Offer*>
void* g_0_0 = (void*)(Offer*(*)(unsigned int,Offer*))&std::_Allocate<Offer >;
