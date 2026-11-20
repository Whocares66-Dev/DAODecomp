#define _SECURE_SCL 1
#include <algorithm>

namespace D3DDriver {
struct Vec4 { float x, y, z, w; };
struct D3DUmbraRenderer {
    struct __declspec(align(16)) DebugLine { Vec4 from, to; unsigned int c0, c1, c2, c3; DebugLine& operator=(const DebugLine& o) { from = o.from; to = o.to; c0 = o.c0; c1 = o.c1; c2 = o.c2; c3 = o.c3; return *this; } };
};
}

typedef D3DDriver::D3DUmbraRenderer::DebugLine DL;

// FUNCTION: 0x008229E0 std::_Copy_backward_opt<D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine*>
template DL* std::_Copy_backward_opt<DL*, DL*>(DL*, DL*, DL*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
