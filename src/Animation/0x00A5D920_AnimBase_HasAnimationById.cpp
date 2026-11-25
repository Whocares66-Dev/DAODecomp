#include "AnimModelLods.h"
#include "GdaTables.h"

// FUNCTION: 0x00A5D920
bool AnimBase::HasAnimationById(unsigned int id, void* arg)
{
    bool result = false;
    if (id == 0) {
        return false;
    }
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        if (model->AsAnimatable()) {
            unsigned char found = 0;
            ECBase::ECString* name = GdaTables::GetAnimName(id, &found);
            if (found != 0) {
                result = IsAnimationLoaded(name, arg);
            }
        }
    }
    return result;
}
