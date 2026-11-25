// Candidate for 0x00A5EFA0 AnimBase::GetWeight.
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "dao_vc8_intrin.h"

class AnimTree;

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual AnimTree* vf4C();
};

class AnimTree {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual float vf50();
    virtual float vf54(void* treeName, void* name);
};



// FUNCTION: 0x00A5EFA0
float AnimBase::GetWeight(void* name, void* treeName)
{
    volatile float result = 0.0f;
    AnimModel* model = (AnimModel *)(modelLods->currentModel);
    if (model != 0) {
        AnimTree* tree = model->vf4C();
        if (tree != 0) {
            if (treeName == 0) {
                treeName = FindTreeNameForClip((const ECBase::ECString *)(name));
            }
            if (treeName != 0) {
                result = tree->vf54(treeName, name);
            }
            return result;
        }
        _ReadWriteBarrier();
        return result;
    }
    _ReadWriteBarrier();
    return result;
}
