#include <windows.h>

class GRefCountBaseImpl {
public:
    void AddRef();
    int unk0;
    volatile LONG refCount;
};

// FUNCTION: 0x00419120
void GRefCountBaseImpl::AddRef()
{
    InterlockedExchangeAdd(&refCount, 1);
}
