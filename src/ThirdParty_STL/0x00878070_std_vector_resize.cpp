#include <vector>
#include "D3DDriver/D3DUmbraRenderer.h"
// VC8 cannot pass the aligned DebugLine by value. This unaligned payload
// retains its 48-byte value-parameter ABI for the legacy resize instantiation.
struct DebugLinePayload {
    D3DDriver::LinePair halves[2];
    DebugLinePayload();
    DebugLinePayload(const DebugLinePayload&);
};
// FUNCTION: 0x00878070 std::vector<DebugLinePayload>::resize
template void std::vector<DebugLinePayload>::resize(unsigned int, DebugLinePayload);
