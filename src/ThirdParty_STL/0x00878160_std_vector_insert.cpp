#include <vector>
namespace D3DDriver { class D3DUmbraRenderer { public: struct DebugLine { int d[12]; bool operator==(const DebugLine& o) const { return d[0] == o.d[0]; } bool operator<(const DebugLine& o) const { return d[0] < o.d[0]; } }; }; }
// FUNCTION: 0x00878160 std::vector<D3DDriver::D3DUmbraRenderer::DebugLine>::insert
template class std::vector<D3DDriver::D3DUmbraRenderer::DebugLine>;
