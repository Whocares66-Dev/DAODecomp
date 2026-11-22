#include "D3DDriver/D3DUmbraRenderer.h"

struct DebugLineCopy {
    std::allocator<D3DDriver::DebugLine> alloc;
    D3DDriver::DebugLine* Copy(D3DDriver::DebugLine* first, D3DDriver::DebugLine* last, D3DDriver::DebugLine* dest);
};
// FUNCTION: 0x00877CE0 DebugLineCopy::Copy
D3DDriver::DebugLine* DebugLineCopy::Copy(D3DDriver::DebugLine* first, D3DDriver::DebugLine* last, D3DDriver::DebugLine* dest) {
    return stdext::unchecked_uninitialized_copy(first, last, dest, alloc);
}
