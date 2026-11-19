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

struct TintBlock { int d[47];  TintBlock& operator=(const TintBlock& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12]; d[13] = o.d[13]; d[14] = o.d[14]; d[15] = o.d[15]; d[16] = o.d[16]; d[17] = o.d[17]; d[18] = o.d[18]; d[19] = o.d[19]; d[20] = o.d[20]; d[21] = o.d[21]; d[22] = o.d[22]; d[23] = o.d[23]; d[24] = o.d[24]; d[25] = o.d[25]; d[26] = o.d[26]; d[27] = o.d[27]; d[28] = o.d[28]; d[29] = o.d[29]; d[30] = o.d[30]; d[31] = o.d[31]; d[32] = o.d[32]; d[33] = o.d[33]; d[34] = o.d[34]; d[35] = o.d[35]; d[36] = o.d[36]; d[37] = o.d[37]; d[38] = o.d[38]; d[39] = o.d[39]; d[40] = o.d[40]; d[41] = o.d[41]; d[42] = o.d[42]; d[43] = o.d[43]; d[44] = o.d[44]; d[45] = o.d[45]; d[46] = o.d[46]; return *this; } bool operator==(const TintBlock& o) const { return d[0] == o.d[0]; } bool operator<(const TintBlock& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0069FC50 std::_Copy_backward_opt<TintBlock*>
void* g_0_0 = (void*)(TintBlock*(*)(TintBlock*,TintBlock*,TintBlock*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<TintBlock*,TintBlock* >;
void* g_0_1 = (void*)(TintBlock*(*)(TintBlock*,TintBlock*,TintBlock*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<TintBlock*,TintBlock*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(TintBlock*(*)(TintBlock*,TintBlock*,TintBlock*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<TintBlock*,TintBlock*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(TintBlock*(*)(TintBlock*,TintBlock*,TintBlock*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<TintBlock*,TintBlock*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(TintBlock*(*)(TintBlock*,TintBlock*,TintBlock*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<TintBlock*,TintBlock*,std::forward_iterator_tag >;
