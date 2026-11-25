#include "CCObject.h"

class VfxManager {
public:
    static VfxManager* Get();
    void Remove(int handle, int immediate);
};

// FUNCTION: 0x00695360
void CCObject::RemoveVfx(int handle, int immediate)
{
    VfxManager::Get()->Remove(handle, immediate);
}