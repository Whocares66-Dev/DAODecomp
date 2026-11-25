struct AnimModelLods {
    int pad0;
    void* currentModel;
};

#include "AnimBase.h"


namespace GdaTables {
    void* __cdecl GetAnimName(int id, bool* out);
}

// FUNCTION: 0x00A5D2E0
bool AnimBase::StopAnimationById(int id)
{
    bool flag = false;
    void* clip;
    if (id == 0) {
        return false;
    }
    clip = GdaTables::GetAnimName(id, &flag);
    bool result = flag;
    if (modelLods->currentModel != 0 && result == true) {
        result = StopAnimation(*(ECBase::ECString*)clip, 0);
    }
    return result;
}
