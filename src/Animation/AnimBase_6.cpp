#include "AnimModelLods.h"
#include "AnimBase.h"
#include "RootMotion.h"  // verified class header (tools/adopt.py)

class AnimModelPart {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30(int arg);
};

class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual AnimModelPart* unk4C();
};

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

// From src/Animation/0x00A5D330_AnimBase_ForwardAnimatable30.cpp
// FUNCTION: 0x00A5D330
void AnimBase::ForwardAnimatable30(int arg)
{
    AnimModel* m = (AnimModel *)(modelLods->currentModel);
    if (m) {
        AnimModelPart* p = m->unk4C();
        if (p) {
            p->unk30(arg);
        }
    }
}

// From src/Animation/0x00A5E670_AnimBase_PlayAnimationById.cpp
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
