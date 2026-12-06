#include "PCH/CorePCH.h"
#include "Core/ListQueue.h"

// FUNCTION: 0x004C5C60
template <> Core::ListQueue<void *>::ListQueue(void *fallback) : ECBase::ECList<void *>(CopyFallback(), fallback)
{
}
