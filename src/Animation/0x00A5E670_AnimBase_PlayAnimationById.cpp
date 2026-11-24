#include "RootMotion.h"  // verified class header (tools/adopt.py)
#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(unsigned int id, bool* found);
};



__declspec(align(16)) struct AnimBuf16 {
    int a, b, c, d;
};

struct AnimBuf28 {
    int a, b, c, d;
};


// FUNCTION: 0x00A5E670
bool AnimBase::PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion)
{
    AnimBuf16 orientBuf;
    AnimBuf28 posBuf;
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = PlayAnimationByName(name, treeName, speed, startOffset, weight, blend);
        if (startRootMotion && found) {
            void* node = GetNodeById(animId);
            rootMotion.Start(node, GetPosition(&posBuf), GetOrientation(&orientBuf), speed);
        }
    }
    return found;
}
