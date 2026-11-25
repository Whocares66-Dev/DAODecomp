#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(int clipId, bool* found);
};


// FUNCTION: 0x00A5F440
void* AnimBase::GetClipRootTreeName(int clipId)
{
    void* result = 0;
    bool found = false;
    void* name = GdaTables::GetAnimName(clipId, &found);
    if (found) {
        result = FindTreeNameForClip((const ECBase::ECString *)(name));
    }
    return result;
}
