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
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

// AnimTbi::blendCurves uses this key and value (0x00A692A0, 0x00A69460).
// Its node has color/isNil at +0x18/+0x19.
typedef std::pair<const wchar_t*, const wchar_t*> BlendCurveKey;
// FUNCTION: 0x00A690E0 std::_Tree::_Min
template class std::_Tree<std::_Tmap_traits<BlendCurveKey,void*,std::less<BlendCurveKey>,std::allocator<std::pair<const BlendCurveKey,void*> >,false> >;

