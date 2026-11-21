#include <vector>
#include <algorithm>
typedef std::vector<void*>::iterator Iter;
// FUNCTION: 0x0086B2A0 std::remove
Iter (*force_it)(Iter, Iter, void* const&) = &std::remove<Iter, void*>;
