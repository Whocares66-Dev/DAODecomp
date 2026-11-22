#include <algorithm>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)
typedef D3DDriver::DebugLine DebugLine;
namespace std {
template<> void _Construct(DebugLine* p, const DebugLine& other) {
    if (p) { new (&p->from) Math::VectorUA4f(&other.from);
    new (&p->to) Math::VectorUA4f(&other.to);
    *reinterpret_cast<D3DDriver::Vec4*>(&p->c0) = *reinterpret_cast<const D3DDriver::Vec4*>(&other.c0); }
}
}
// FUNCTION: 0x00877BB0 std::_Uninit_fill_n<D3DDriver::DebugLine*,unsigned int,D3DDriver::DebugLine,std::allocator<D3DDriver::DebugLine>>
template void std::_Uninit_fill_n(DebugLine*, unsigned int, const DebugLine&, std::allocator<DebugLine>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);




