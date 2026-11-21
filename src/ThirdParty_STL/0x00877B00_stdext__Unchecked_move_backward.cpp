#include <vector>
#include <algorithm>

namespace D3DDriver {
struct Vec4 { float x, y, z, w; };
class D3DUmbraRenderer {
public:
    struct __declspec(align(16)) DebugLine {
        Vec4 from, to;
        unsigned int c0, c1, c2, c3;
        DebugLine& operator=(const DebugLine& o) {
            from = o.from; to = o.to;
            c0 = o.c0; c1 = o.c1; c2 = o.c2; c3 = o.c3;
            return *this;
        }
    };
};
}
typedef D3DDriver::D3DUmbraRenderer::DebugLine DL;
// FUNCTION: 0x00877B00 stdext::_Unchecked_move_backward<D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine*>
DL* (*g_moveBackward)(DL*, DL*, DL*) = &stdext::_Unchecked_move_backward<DL*, DL*>;
