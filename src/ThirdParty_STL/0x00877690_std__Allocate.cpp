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
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00877690 std::_Allocate<D3DDriver::DebugLine>
void* g_0_0 = (void*)(D3DDriver::DebugLine*(*)(unsigned int, D3DDriver::DebugLine*))&std::_Allocate<D3DDriver::DebugLine>;
