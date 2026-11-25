#include "CCObject.h"
#include "CCArea.h"
#include "VisualEffectParams.h"

class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

// FUNCTION: 0x00697830
int CCObject::CreateVisual(int a0, int a1, int a2, int a3, int a4)
{
    int result = a1;
    CCArea* area = GetArea();
    bool ok = HasAnimationModel() || vf14() != 0;
    if (area != 0 && area->loadedFromSave == 0 && ok) {
        VisualEffectParams* params = (VisualEffectParams*)a0;
        params->owner = CGameObject_data.Get();
        result = VfxManager::Get()->Place(params, a1, a2, 0, 0, 0);
    }
    return result;
}
