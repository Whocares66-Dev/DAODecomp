class AnimModelLods {
public:
    bool HasAnyLodSlot();
};

#include "AnimBase.h"


// FUNCTION: 0x00A5CB20
bool AnimBase::HasAnyLodSlot()
{
    bool r = false;
    if (modelLods)
        r = modelLods->HasAnyLodSlot();
    return r;
}
