#include <new>
namespace NXU
{
void releaseCollectionMemory(void *p);
}
// Frees collection memory: forwards to operator delete.
// FUNCTION: 0x008B5AA0
void NXU::releaseCollectionMemory(void *p)
{
    ::operator delete(p);
}
