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

struct Resources { void Release(); };
struct Elem4 { int value; ~Elem4() { ((Resources*)this)->Release(); } };
// FUNCTION: 0x00574F40 std::vector<Elem4>::_Destroy
template class std::vector<Elem4>;
