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

namespace D3DDriver {
class D3DUmbraRenderer {
public:
    __declspec(align(16)) struct DebugLine {
        float from[4];
        float to[4];
        unsigned int color[4];
    };
};
}
// FUNCTION: 0x00877690 std::_Allocate<D3DDriver::D3DUmbraRenderer::DebugLine>
void* g_0_0 = (void*)(D3DDriver::D3DUmbraRenderer::DebugLine*(*)(unsigned int, D3DDriver::D3DUmbraRenderer::DebugLine*))&std::_Allocate<D3DDriver::D3DUmbraRenderer::DebugLine>;
