#include <vector>
#include <algorithm>
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)

typedef D3DDriver::DebugLine DL;
// FUNCTION: 0x00877B00 stdext::_Unchecked_move_backward<D3DDriver::DebugLine*,D3DDriver::DebugLine*>
DL* (*g_moveBackward)(DL*, DL*, DL*) = &stdext::_Unchecked_move_backward<DL*, DL*>;
