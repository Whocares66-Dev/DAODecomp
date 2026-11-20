#include <windows.h>

class GRefCountedObject {
public:
    void AddRef();
    char pad0[0x18];
    volatile LONG refCount;
};

// FUNCTION: 0x009471C0
void GRefCountedObject::AddRef()
{
    InterlockedExchangeAdd(&refCount, 1);
}
