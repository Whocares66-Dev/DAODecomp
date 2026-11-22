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
// Keep the header's layout-only vector separate from the VC8 STL template.
#define vector LightReferenceVectorLayout
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
#undef vector

// FUNCTION: 0x00A6D410 std::vector<__int64>::insert
template class std::vector<__int64 >;
