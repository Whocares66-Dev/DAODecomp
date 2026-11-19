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

namespace Math { struct Vector4f { int d[4];   bool operator==(const Vector4f& o) const { return d[0] == o.d[0]; } bool operator<(const Vector4f& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004563C0 std::_Uninit_fill_n<Math::Vector4f*>
void* g_0_0 = (void*)(void(*)(Math::Vector4f*,unsigned int,const Math::Vector4f&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Math::Vector4f*,unsigned int,Math::Vector4f >;
void* g_0_1 = (void*)(void(*)(Math::Vector4f*,unsigned int,const Math::Vector4f&,std::allocator<Math::Vector4f >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Math::Vector4f*,unsigned int,Math::Vector4f,std::allocator<Math::Vector4f > >;
void* g_0_2 = (void*)(void(*)(Math::Vector4f*,unsigned int,const Math::Vector4f&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Math::Vector4f*,unsigned int,Math::Vector4f >;
void* g_0_3 = (void*)(void(*)(Math::Vector4f*,unsigned int,const Math::Vector4f&,std::allocator<Math::Vector4f >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Math::Vector4f*,unsigned int,Math::Vector4f,std::allocator<Math::Vector4f > >;
