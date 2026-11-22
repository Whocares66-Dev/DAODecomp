#include <memory>
#include "SmartData/TokenPath.h"
namespace std {
template<> __declspec(noinline) void _Construct(SmartData::TokenPath* p, const SmartData::TokenPath& v) { ::new ((void*)p) SmartData::TokenPath(v); }
}
// FUNCTION: 0x005C6350 std::_Uninit_copy<SmartData::TokenPath*,SmartData::TokenPath*,std::allocator<SmartData::TokenPath>>
void* force_it = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*, std::allocator<SmartData::TokenPath>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<SmartData::TokenPath*, SmartData::TokenPath*, std::allocator<SmartData::TokenPath>>;
