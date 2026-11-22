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

// FUNCTION: 0x00512240 std::vector<Elem16>::erase
template<>
std::vector<Elem16>::iterator std::vector<Elem16>::erase(iterator first, iterator last)
{
    // This shared erase body only copies the tail and updates the end pointer.
    if (first != last)
        _Mylast = stdext::unchecked_copy(_VEC_ITER_BASE(last), _Mylast,
                                        _VEC_ITER_BASE(first));
    return first;
}


// Retain the specialized inline member in this translation unit.
std::vector<Elem16>::iterator (std::vector<Elem16>::* const elem16Erase)(
    std::vector<Elem16>::iterator, std::vector<Elem16>::iterator) =
    &std::vector<Elem16>::erase;