#include "AnimModelLods.h"
#include "AnimBase.h"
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
    virtual bool vf40(void* tree, void* clips, float a, float b);
    virtual void vf44();
    virtual void vf48();
    virtual void* vf4C();
};


namespace Core {
    class Vector {
    public:
        void* VectorAtOrEmpty(unsigned int index);
    };
}


// FUNCTION: 0x00A5F010
bool AnimBase::ForwardClipGroup40(void* clips, float a, float b)
{
    bool result = false;
    AnimModel* model = (AnimModel *)(modelLods->currentModel);
    if (model != 0) {
        AnimModel* m2 = (AnimModel*)model->vf4C();
        if (m2 != 0) {
            void* tree = ((Core::Vector*)clips)->VectorAtOrEmpty(0);
            tree = FindTreeNameForClip((const ECBase::ECString *)(tree));
            if (tree != 0) {
                result = m2->vf40(tree, clips, a, b);
            }
        }
    }
    return result;
}
