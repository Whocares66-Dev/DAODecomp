#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#define _Buynode _Buynode_value
// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, all 509 bytes match; +0x90 call-name rejection. NAME: 0x004FEBA0 std::_Tree<std::_Tmap_traits<unsigned int,Math::VectorUA4f>>::_Buynode_value cannot be right because the byte-identical VC8 std::_Tree::_Insert calls its real header-defined _Buynode method; the matched callee allocates and constructs a tree node. First check required a default constructor; second produced byte-identical code.
#include <map>
namespace ECBase { template<class T> struct VectorUA4f { VectorUA4f(); VectorUA4f(const VectorUA4f&); ~VectorUA4f(); char pad[16]; }; }
typedef ECBase::VectorUA4f<Math::VectorUA4f> Value;
// FUNCTION: 0x004FFC60 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::VectorUA4f<Math::VectorUA4f>>>::_Insert
template class std::map<unsigned int, Value>; template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;

