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
    virtual AnimModel* GetSubModel();     // slot 0x4c
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool MatchClip(void* clip, void* tree);   // slot 0x70
    virtual bool MatchClip2(void* clip, void* tree);  // slot 0x74
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class GdaTables {
public:
    static void* GetAnimName(unsigned int animId, unsigned char* ok);
};

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0x18 - 4];
    AnimModelLods* modelLods;

    void* FindTreeNameForClip(void* clipName);
    int GetAnimationState(unsigned int animId);
};

// FUNCTION: 0x00A5E8A0
int AnimBase::GetAnimationState(unsigned int animId)
{
    int result = 0;
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        unsigned char flag = 0;
        void* clipName = GdaTables::GetAnimName(animId, &flag);
        if (flag != 0) {
            AnimModel* sub = model->GetSubModel();
            if (sub != 0) {
                void* tree = FindTreeNameForClip(clipName);
                if (tree != 0) {
                    if (sub->MatchClip(clipName, tree)) {
                        result = 1;
                    } else if (sub->MatchClip2(clipName, tree)) {
                        result = 2;
                    }
                }
            }
        }
    }
    return result;
}
