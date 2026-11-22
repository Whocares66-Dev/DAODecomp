#include "AddInItem.h"  // verified class header (tools/adopt.py)
namespace std { template<class T> void __stdcall _Destroy_range(T* first, T* last) { for (; first != last; first = (T*)((char*)first + 0x1d0)) first->~T(); } }
// FUNCTION: 0x004A1FA0 std::_Destroy_range<AddInItem *>
template void std::_Destroy_range<AddInItem>(AddInItem*, AddInItem*);
