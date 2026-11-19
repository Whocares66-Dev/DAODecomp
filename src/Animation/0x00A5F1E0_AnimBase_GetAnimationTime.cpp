#include <windows.h>

int _ftol2_sse();

class AnimTree {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual float GetClipTime(void* clip, void* name);
};

class AnimModel {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual AnimTree* GetRootTree();
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x14];
    void* sceneInstance;
    AnimModelLods* modelLods;
    void* FindTreeNameForClip(void* clipName);
    int GetAnimationTime(void* name);
};

// FUNCTION: 0x00A5F1E0
int AnimBase::GetAnimationTime(void* name)
{
    int result = 0;
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        AnimTree* tree = model->GetRootTree();
        if (tree != 0) {
            void* clip = FindTreeNameForClip(name);
            if (clip != 0) {
                float t = tree->GetClipTime(clip, name);
                float ms = (float)(t * 1000.0);
                result = (int)ms;
            }
        }
    }
    return result;
}
