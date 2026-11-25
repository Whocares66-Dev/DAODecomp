#include "CCArea.h"
#include "CCObject.h"
#include "LoadVFXTask.h"

// No header declares the effect class yet: CCVisualEffect is a CCObject (its vftable 0x00B23EF4 holds
// CCObject::SetShownInRoom at slot 77, the call below).
class CCVisualEffect : public CCObject {
};

// pooledVfx's element, or the area's empty element past the end (inline in the exe: no range check of its own)
// The exe reloads the array's start for every test and access: read through volatile.
static __forceinline unsigned int PooledVfxCount(ECBase::ECDynArray<PooledVfx>& vfx)
{
    PooledVfx* first = *(PooledVfx* volatile*)&vfx.RawFirstRef();
    return first == 0 ? 0 : (unsigned int)(*(PooledVfx* volatile*)&vfx.RawLastRef() - first);
}
static __forceinline PooledVfx* PooledVfxAt(ECBase::ECDynArray<PooledVfx>& vfx, unsigned int i)
{
    return i < PooledVfxCount(vfx) ? *(PooledVfx* volatile*)&vfx.RawFirstRef() + i : &CCArea::s_emptyPooledVfx;
}

// FUNCTION: 0x0067D110
void CCArea::StopVfxByKey(int key)
{
    for (unsigned int i = 0; i < PooledVfxCount(pooledVfx); ++i) {
        if (PooledVfxAt(pooledVfx, i)->key == key) {
            CCVisualEffect* effect = VfxManager::Get()->Find(PooledVfxAt(pooledVfx, i)->handle);
            if (effect != 0) {
                effect->SetShownInRoom(0);
            }
            PooledVfxAt(pooledVfx, i)->free = 1;
            PooledVfxAt(pooledVfx, i)->key = -1;
            return;
        }
    }
}
