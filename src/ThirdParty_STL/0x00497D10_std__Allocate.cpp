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

struct AddInItem { std::vector<int> v; int d[112];   bool operator==(const AddInItem& o) const { return d[0] == o.d[0]; } bool operator<(const AddInItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00497D10 std::_Allocate<AddInItem*>
void* g_0_0 = (void*)(AddInItem*(*)(unsigned int,AddInItem*))&std::_Allocate<AddInItem >;
