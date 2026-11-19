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

namespace Online { struct DatedRecord { int d[27];   bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004895E0 std::copy<Online::DatedRecord*>
void* g_0_0 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*))&std::copy<Online::DatedRecord*,Online::DatedRecord* >;
void* g_0_1 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*))&stdext::unchecked_copy<Online::DatedRecord*,Online::DatedRecord* >;
