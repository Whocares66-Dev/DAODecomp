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

// FUNCTION: 0x00A53C50 std::vector<Elem16>::_Ufill
template<>
Elem16* std::vector<Elem16>::_Ufill(Elem16* ptr, size_type count, const Elem16& value)
{
    stdext::unchecked_uninitialized_fill_n(ptr, count, value, this->_Alval);
    // Preserve this instantiation's original 16-byte record stride.
    return reinterpret_cast<Elem16*>(reinterpret_cast<char*>(ptr) + count * 16);
}

void InstantiateUfill(std::vector<Elem16>& values, const Elem16& value) { values.push_back(value); }
