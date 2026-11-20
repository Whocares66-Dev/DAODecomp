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
class AddInItem { public: std::wstring w00; int pad[(0x124 - 0x1c)/4]; AddInItem(); ~AddInItem(); };
// FUNCTION: 0x00480ED0 std::vector<AddInItem>::_Ufill
template class std::vector<AddInItem>;
