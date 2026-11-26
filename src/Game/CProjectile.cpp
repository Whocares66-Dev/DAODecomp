#include "AttackRecordList.h"  // verified class header (tools/adopt.py)
#include "CProjectile.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "dao_vc8_intrin.h"

// out of line in the exe (the 4-byte resize 0x005AE960)
template<> void std::vector<unsigned int>::resize(size_type newSize);

// inline in the exe: a trail switched on or off starts or stops fading
static __forceinline void SetTrailActive(GraphicsStructures::ObjectNodeWeapontrail* trail, bool on)
{
    if (trail->enabled != on) {
        trail->curved = false;
        trail->enabled = on;
        trail->resetPending = on;
        trail->fading = !on;
        if (trail->fading)
            trail->fadeProgress = 0.0f;
    }
}

// From src/Game/0x007E68A0_CProjectile_GetAttackRecord.cpp
// FUNCTION: 0x007E68A0
AttackRecord* CProjectile::GetAttackRecord()
{
    return (AttackRecord*)(records.Get(0));
}

// From src/Game/0x007E7FC0_CProjectile_SetWeaponTrailsActive.cpp
// FUNCTION: 0x007E7FC0
void CProjectile::SetWeaponTrailsActive(bool active)
{
    if (attachedVfxHandle == -1) {
        Graphics::IBaseObject* model = GetAnimation()->modelLods->currentModel;
        if (model != 0) {
            static ECBase::ECDynArray<unsigned int> s_trailObjects(0);
            s_trailObjects.resize(0);
            model->GetNodesOfKind(0x15, &s_trailObjects);
            for (unsigned int i = 0; i < s_trailObjects.size(); ++i) {
                unsigned int* element = &s_trailObjects.ElementAt(i);
                _ReadWriteBarrier();  // the exe takes the element's address before it reads it
                Graphics::IRenderableNode* node = reinterpret_cast<Graphics::IRenderableNode*>(*element);
                SetTrailActive(static_cast<GraphicsStructures::ObjectNodeWeapontrail*>(node), active);
            }
        }
    }
}
