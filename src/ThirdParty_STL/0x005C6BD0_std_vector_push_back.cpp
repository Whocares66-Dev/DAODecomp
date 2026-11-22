// Keep VC8's wide-string alias separate from the verified header's declaration.
#define wstring VC8WString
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
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C6BD0 std::vector<SmartData::TokenPath>::push_back
template void std::vector<SmartData::TokenPath>::push_back(const SmartData::TokenPath&);
