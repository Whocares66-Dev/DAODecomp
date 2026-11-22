#include <memory>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)
namespace std {
template<> void _Construct<D3DDriver::DebugLine, D3DDriver::DebugLine>(D3DDriver::DebugLine*, const D3DDriver::DebugLine&);
}
// FUNCTION: 0x00877B30 std::_Uninit_copy<D3DDriver::DebugLine*,D3DDriver::DebugLine*,std::allocator<D3DDriver::DebugLine>>
template D3DDriver::DebugLine* std::_Uninit_copy(D3DDriver::DebugLine*, D3DDriver::DebugLine*, D3DDriver::DebugLine*, std::allocator<D3DDriver::DebugLine>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
