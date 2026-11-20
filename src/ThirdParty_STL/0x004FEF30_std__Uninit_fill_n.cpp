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

struct MaterialTextureDeclaration { int data[16]; MaterialTextureDeclaration(const MaterialTextureDeclaration& other); ~MaterialTextureDeclaration(); };
// FUNCTION: 0x004FEF30 std::_Uninit_fill_n<MaterialTextureDeclaration*>
void* g_0_0 = (void*)(void(*)(MaterialTextureDeclaration*,unsigned int,const MaterialTextureDeclaration&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<MaterialTextureDeclaration*,unsigned int,MaterialTextureDeclaration>;
void* g_0_1 = (void*)(void(*)(MaterialTextureDeclaration*,unsigned int,const MaterialTextureDeclaration&,std::allocator<MaterialTextureDeclaration>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<MaterialTextureDeclaration*,unsigned int,MaterialTextureDeclaration,std::allocator<MaterialTextureDeclaration> >;
void* g_0_2 = (void*)(void(*)(MaterialTextureDeclaration*,unsigned int,const MaterialTextureDeclaration&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<MaterialTextureDeclaration*,unsigned int,MaterialTextureDeclaration>;
void* g_0_3 = (void*)(void(*)(MaterialTextureDeclaration*,unsigned int,const MaterialTextureDeclaration&,std::allocator<MaterialTextureDeclaration>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<MaterialTextureDeclaration*,unsigned int,MaterialTextureDeclaration,std::allocator<MaterialTextureDeclaration> >;
