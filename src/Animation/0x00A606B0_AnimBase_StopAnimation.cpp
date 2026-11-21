namespace std { class wstring { public: int pad[5]; unsigned size; unsigned capacity; }; }
namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

class GdaTables {
public:
    static void* __cdecl GetAnimNameOrEmpty(unsigned int animId);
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
    virtual void vf20();
    virtual bool vf24(void* tree, void* clip);
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual AnimModel* vf4C();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class RootMotion {
public:
    char pad0[0x40];
    void Reset();
};

struct AnimClip {
    char pad0[0xc];
    unsigned int animId;
};

class AnimBase {
public:
    int pad0[0x18 / 4];
    AnimModelLods* modelLods;
    int pad1[(0x80 - 0x1C) / 4];
    RootMotion rootMotion;
    AnimClip* rootMotionClip;

    const ECBase::ECString* FindTreeNameForClip(const ECBase::ECString& clipName);
    void ReleaseClipAttachments(const std::wstring& clip);
    bool StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree);
};

// FUNCTION: 0x00A606B0
bool AnimBase::StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree)
{
    AnimModel* model;
    bool result = false;
    if (rootMotionClip != 0) {
        void* name = GdaTables::GetAnimNameOrEmpty(rootMotionClip->animId);
        if (clip.operator==(*(ECBase::ECString*)name)) {
            rootMotion.Reset();
        }
    }
    AnimModelLods* __restrict lods = modelLods;
    model = lods->currentModel;
    if (model != 0) {
        AnimModel* m = model->vf4C();
        if (m != 0) {
            if (tree == 0 || *(int*)((char*)tree + 0x14) == 0) {
                tree = FindTreeNameForClip(clip);
            }
            if (tree != 0) {
                result = m->vf24((void*)tree, (void*)&clip);
                ReleaseClipAttachments((const std::wstring&)clip);
            }
        }
    }
    return result;
}

