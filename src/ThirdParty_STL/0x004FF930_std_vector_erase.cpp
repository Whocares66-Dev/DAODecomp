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
#include "Elem16.h"  // verified class header (tools/adopt.py)

namespace stdext { template<> Elem16* unchecked_copy<Elem16*, Elem16*>(Elem16*, Elem16*, Elem16*); }
// FUNCTION: 0x004FF930 std::vector<Elem16>::erase
template std::vector<Elem16>::iterator std::vector<Elem16>::erase(std::vector<Elem16>::iterator, std::vector<Elem16>::iterator);

