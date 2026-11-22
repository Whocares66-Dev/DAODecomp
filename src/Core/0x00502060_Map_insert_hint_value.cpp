// best attempt, score 32 (0 = match), openai:gpt-6.1-terra: 1 check, score 32, 0 bytes differ: real VC8 std::_Tree::insert(hint,value) instantiated from <map>. NAME: 0x00501850 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::_Insert and 0x00501E40 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::insert cannot be right: byte-identical VC8 std::_Tree implementation calls its own _Insert and insert members; all eight reference problems are these two misnamed callees.
#include <map>
#include "Math/VectorUA4f.h"
namespace ECBase { template<class T> struct ECDynArray { char pad[16]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); ECDynArray& operator=(const ECDynArray&); }; }
// FUNCTION: 0x00502060 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::insert
template class std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f> >;
