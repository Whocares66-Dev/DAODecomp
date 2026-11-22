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

// The original instantiation used a 16-byte element capacity bound.
template <>
inline std::list<Elem16>::size_type std::list<Elem16>::max_size() const
{
    return size_type(-1) / 16;
}

// FUNCTION: 0x00632C00 std::list<Elem16>::_Incsize
template void std::list<Elem16>::_Incsize(std::list<Elem16>::size_type);