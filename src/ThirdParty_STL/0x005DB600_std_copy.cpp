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

struct AddInRecord { int d[169];   bool operator==(const AddInRecord& o) const { return d[0] == o.d[0]; } bool operator<(const AddInRecord& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005DB600 std::copy<AddInRecord*>
void* g_0_0 = (void*)(AddInRecord*(*)(AddInRecord*,AddInRecord*,AddInRecord*))&std::copy<AddInRecord*,AddInRecord* >;
void* g_0_1 = (void*)(AddInRecord*(*)(AddInRecord*,AddInRecord*,AddInRecord*))&stdext::unchecked_copy<AddInRecord*,AddInRecord* >;
