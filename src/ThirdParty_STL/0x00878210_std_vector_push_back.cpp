#include <vector>
namespace D3DDriver { namespace D3DUmbraRenderer {
struct DebugLine { int data[12]; DebugLine(); DebugLine(const DebugLine&); ~DebugLine(); };
} }
// FUNCTION: 0x00878210 std::vector<D3DDriver::D3DUmbraRenderer::DebugLine>::push_back
template class std::vector<D3DDriver::D3DUmbraRenderer::DebugLine>;
