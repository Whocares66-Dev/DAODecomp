// Stand-ins for AnimBase::PlayAnimationByName (0x00A5F860)

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


    class ScopedLock {
    public:
        int pad[2];
        ScopedLock(void* mutex, bool lockNow);
        ~ScopedLock();
    };
}

class StringList {
public:
    bool Contains(void* str);
    char pad[0x10];
};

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
    virtual bool vf20(void* tree, void* name, float speed, float startOffset);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool vf48(void* tree, void* name, float weight, float blend);
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool vf70(void* name, void* tree);
};

class AnimModelHolder {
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
    virtual AnimModel* GetModel();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelHolder* currentModel;
};

class AnimBase {
public:
    int pad0[0x18 / 4];
    AnimModelLods* modelLods;
    char pad1[0x64 - 0x1C];
    StringList treeNames;
    char pad2[0xF4 - 0x74];
    Multithreading::Mutex mutex;

    void* FindTreeNameForClip(void* clipName);
    void FadeInTreeIfSilent(void* tree, float blend);
    bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
};

// FUNCTION: 0x00A5F860
bool AnimBase::PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend)
{
    bool result = false;
    AnimModelHolder* holder = modelLods->currentModel;
    if (holder != 0) {
        AnimModel* model = holder->GetModel();
        if (model != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tree = treeName;
            if (treeName == 0 || !treeNames.Contains(treeName)) {
                tree = FindTreeNameForClip(name);
            }
            if (tree != 0) {
                if (!model->vf70(name, tree)) {
                    FadeInTreeIfSilent(tree, blend);
                }
                result = model->vf20(tree, name, speed, startOffset);
                if (result) {
                    result = model->vf48(tree, name, weight, blend);
                }
            }
        }
    }
    return result;
}
