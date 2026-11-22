// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /arch:SSE2
#define _SECURE_SCL 1
#include "D3DDriver/D3DUmbraRenderer.h"
#include <algorithm>

typedef D3DDriver::DebugLine DL;

// FUNCTION: 0x008778D0 std::_Copy_backward_opt<D3DDriver::DebugLine*,D3DDriver::DebugLine*>
template DL* std::_Copy_backward_opt<DL*, DL*>(DL*, DL*, DL*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
