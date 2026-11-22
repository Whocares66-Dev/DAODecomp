#define wstring NativeWString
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
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

namespace InputMapper { bool operator==(const Entry&, const Entry&); bool operator<(const Entry&, const Entry&); }
// FUNCTION: 0x0087C490 std::vector<InputMapper::Entry>::push_back
template void std::vector<InputMapper::Entry>::push_back(const InputMapper::Entry&);


