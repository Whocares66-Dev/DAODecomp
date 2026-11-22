#include <algorithm>
#include "SmartData/TokenPath.h"

inline void* SmartData::TokenPath::operator=(const TokenPath& other)
{
    reinterpret_cast<int*>(this)[0] = reinterpret_cast<const int*>(&other)[0];
    reinterpret_cast<int*>(this)[1] = reinterpret_cast<const int*>(&other)[1];
    reinterpret_cast<int*>(this)[2] = reinterpret_cast<const int*>(&other)[2];
    reinterpret_cast<int*>(this)[3] = reinterpret_cast<const int*>(&other)[3];
    reinterpret_cast<int*>(this)[4] = reinterpret_cast<const int*>(&other)[4];
    reinterpret_cast<int*>(this)[5] = reinterpret_cast<const int*>(&other)[5];
    reinterpret_cast<int*>(this)[6] = reinterpret_cast<const int*>(&other)[6];
    reinterpret_cast<int*>(this)[7] = reinterpret_cast<const int*>(&other)[7];
    reinterpret_cast<int*>(this)[8] = reinterpret_cast<const int*>(&other)[8];
    reinterpret_cast<int*>(this)[9] = reinterpret_cast<const int*>(&other)[9];
    reinterpret_cast<int*>(this)[10] = reinterpret_cast<const int*>(&other)[10];
    reinterpret_cast<int*>(this)[11] = reinterpret_cast<const int*>(&other)[11];
    reinterpret_cast<int*>(this)[12] = reinterpret_cast<const int*>(&other)[12];
    reinterpret_cast<int*>(this)[13] = reinterpret_cast<const int*>(&other)[13];
    reinterpret_cast<int*>(this)[14] = reinterpret_cast<const int*>(&other)[14];
    reinterpret_cast<int*>(this)[15] = reinterpret_cast<const int*>(&other)[15];
    reinterpret_cast<int*>(this)[16] = reinterpret_cast<const int*>(&other)[16];
    reinterpret_cast<int*>(this)[17] = reinterpret_cast<const int*>(&other)[17];
    reinterpret_cast<int*>(this)[18] = reinterpret_cast<const int*>(&other)[18];
    reinterpret_cast<int*>(this)[19] = reinterpret_cast<const int*>(&other)[19];
    reinterpret_cast<int*>(this)[20] = reinterpret_cast<const int*>(&other)[20];
    reinterpret_cast<int*>(this)[21] = reinterpret_cast<const int*>(&other)[21];
    reinterpret_cast<int*>(this)[22] = reinterpret_cast<const int*>(&other)[22];
    reinterpret_cast<int*>(this)[23] = reinterpret_cast<const int*>(&other)[23];
    reinterpret_cast<int*>(this)[24] = reinterpret_cast<const int*>(&other)[24];
    reinterpret_cast<int*>(this)[25] = reinterpret_cast<const int*>(&other)[25];
    reinterpret_cast<int*>(this)[26] = reinterpret_cast<const int*>(&other)[26];
    reinterpret_cast<int*>(this)[27] = reinterpret_cast<const int*>(&other)[27];
    reinterpret_cast<int*>(this)[28] = reinterpret_cast<const int*>(&other)[28];
    reinterpret_cast<int*>(this)[29] = reinterpret_cast<const int*>(&other)[29];
    reinterpret_cast<int*>(this)[30] = reinterpret_cast<const int*>(&other)[30];
    reinterpret_cast<int*>(this)[31] = reinterpret_cast<const int*>(&other)[31];
    reinterpret_cast<int*>(this)[32] = reinterpret_cast<const int*>(&other)[32];
    reinterpret_cast<int*>(this)[33] = reinterpret_cast<const int*>(&other)[33];
    reinterpret_cast<int*>(this)[34] = reinterpret_cast<const int*>(&other)[34];
    return this;
}

// FUNCTION: 0x005C6190 std::_Copy_backward_opt<SmartData::TokenPath*>
void* g_0_0 = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*,SmartData::TokenPath*,SmartData::TokenPath*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<SmartData::TokenPath*,SmartData::TokenPath* >;
void* g_0_1 = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*,SmartData::TokenPath*,SmartData::TokenPath*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<SmartData::TokenPath*,SmartData::TokenPath*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*,SmartData::TokenPath*,SmartData::TokenPath*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<SmartData::TokenPath*,SmartData::TokenPath*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*,SmartData::TokenPath*,SmartData::TokenPath*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<SmartData::TokenPath*,SmartData::TokenPath*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*,SmartData::TokenPath*,SmartData::TokenPath*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<SmartData::TokenPath*,SmartData::TokenPath*,std::forward_iterator_tag >;

