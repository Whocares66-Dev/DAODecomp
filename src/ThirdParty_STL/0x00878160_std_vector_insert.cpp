#include <vector>

namespace D3DDriver { struct DebugLine; }
template<class T>
struct DebugLineAllocator : std::allocator<T> {
    template<class U> struct rebind { typedef DebugLineAllocator<U> other; };
};
typedef std::vector<D3DDriver::DebugLine, DebugLineAllocator<D3DDriver::DebugLine> > DebugLineVector;
typedef DebugLineVector::iterator DebugLineIterator;

#include "D3DDriver/D3DUmbraRenderer.h"

// FUNCTION: 0x00878160 std::vector<D3DDriver::DebugLine>::insert
template class std::vector<D3DDriver::DebugLine, DebugLineAllocator<D3DDriver::DebugLine> >;
