#include "AnimModelLods.h"
#include "GdaTables.h"

// FUNCTION: 0x00A5F7A0
int AnimBase::GetNodeLengthById(unsigned int id)
{
    int result = 0;
    if (id == 0) return 0;
    AnimClip* clip = GetNodeById(id);
    if (clip) {
        result = clip->GetLengthMs();
    } else {
        Graphics::IBaseObject* model = modelLods->currentModel;
        if (model && model->AsAnimatable()) {
            unsigned char found = 0;
            ECBase::ECString* name = GdaTables::GetAnimName(id, &found);
            if (found) result = GetNodeLengthByName(name);
        }
    }
    return result;
}
