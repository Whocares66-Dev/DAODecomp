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

struct Resource { int data[16]; ~Resource(); };

// FUNCTION: 0x004CD6C0 std::vector<Resource>::_Tidy
template class std::vector<Resource>;
