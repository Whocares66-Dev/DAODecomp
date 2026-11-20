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
namespace Stub { struct Stub { void NoOp(); }; }
struct NxVec3 { float x,y,z; ~NxVec3(); };
inline NxVec3::~NxVec3() { ((Stub::Stub*)this)->NoOp(); }
// FUNCTION: 0x00824460 std::vector<NxVec3>::_Tidy
template class std::vector<NxVec3>;
