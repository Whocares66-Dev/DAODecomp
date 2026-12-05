#include "PCH/CorePCH.h"
#include "Core/ListQueue.h"

// FUNCTION: 0x004C5C60
template <> Core::ListQueue<void *>::ListQueue(void *fallback) : ECBase::ECList<void *>(CopyFallback(), fallback)
{
}

// The queue uses the standard list's out-of-line sentinel allocation.
// FUNCTION: 0x006499B0 std::list<void *>::_Buynode
template __declspec(noinline) std::list<void *>::_Nodeptr std::list<void *>::_Buynode();
