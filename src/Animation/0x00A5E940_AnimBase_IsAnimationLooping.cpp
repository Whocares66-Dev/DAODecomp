class GdaTables {
public:
    static bool __cdecl AnimTypeHasFlag(unsigned int animId, unsigned int mask);
    static void* __cdecl GetAnimName(unsigned int animId, unsigned char* found);
};

namespace GraphicsStructures {
class Object {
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
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual unsigned char IsAnimationNodeLooping(void* clip, void* tree);
};
}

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
    virtual GraphicsStructures::Object* AsAnimatable();
};

class AnimModelLods {
public:
    int unk0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    void* FindTreeNameForClip(void* clipName);
    bool IsAnimationLooping(unsigned int animId);

    int pad0[0x18 / 4];
    AnimModelLods* modelLods;
};

// FUNCTION: 0x00A5E940
bool AnimBase::IsAnimationLooping(unsigned int animId) {
    bool result = false;
    unsigned char found;
    if (modelLods->currentModel) {
        unsigned int id = animId;
        found = 0;
        void* clip = GdaTables::GetAnimName(id, &found);
        if (found) {
            GraphicsStructures::Object* obj = modelLods->currentModel->AsAnimatable();
            if (obj) {
                void* tree = FindTreeNameForClip(clip);
                if (tree) result = (bool)obj->IsAnimationNodeLooping(clip, tree);
                else { if (GdaTables::AnimTypeHasFlag(id, 1) == 1) result = true; else result = false; }
            }
        }
    } else {
        if (GdaTables::AnimTypeHasFlag(animId, 1) == 1) result = true; else result = false;
    }
    return result;
}
