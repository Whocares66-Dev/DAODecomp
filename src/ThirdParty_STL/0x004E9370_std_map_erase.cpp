// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00527960 std::_Tree_const_iterator::operator++ cannot be right because the matching VC8 STL emits a call to const_iterator::_Inc; the existing matched source for 0x00527960 identifies that function as _Inc. All 201 bytes match; score 4 is solely this reference name.
#include <map>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
// FUNCTION: 0x004E9370 std::_Tree<std::_Tmap_traits<unsigned int,Math::VectorUA4f>>::erase
template class std::map<unsigned int, Math::VectorUA4f>; template class std::_Tree<std::_Tmap_traits<unsigned int, Math::VectorUA4f, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Math::VectorUA4f> >, false> >;
