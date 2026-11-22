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
// Keep the verified header's compact container separate from the VC8 STL.
#define std ObjectNodeLightReferenceContainers
#include "Renderer/ObjectNodeLightReference.h"
#undef std

// FUNCTION: 0x00463D20 std::vector<__int64>::insert
template class std::vector<__int64 >;
