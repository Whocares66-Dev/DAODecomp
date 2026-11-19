// Candidate for 0x00A5F9C0 AnimBase::PlayCurrentAnimation

namespace ECBase {
class ECString {
public:
    int pad0[5];
    int size;
    int pad1;
    bool EqualsNoCase(ECString* other);
};
}

class StringList {
public:
    int pad0[4];
    bool Contains(void* str);
};

class RootMotion {
public:
    int pad0[0x70 / 4];
    void Start(void* clip, void* pos, void* orientation, float rate);
};

class ModelPart {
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
    virtual void vf58(void* tree, void* name, float t);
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
    virtual ModelPart* vf4C();
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class BlendCurve {
public:
    int pad0[6];
    float start;
};

class GdaTables {
public:
    static void* __cdecl GetAnimName(int animId, bool* ok);
};

struct __declspec(align(16)) Vec4f { float x, y, z, w; };
struct Vec3f { float x, y, z; };

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor(const void* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned int param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(void* clip, void* tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(void* clips, float a, float b);
    virtual bool StopClipGroup(void* clips);
    virtual bool SetSpeed(void* name, float rate, void* treeName);
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
    virtual void ForwardAnimatable30(int arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    virtual bool AddTree(void* tree, unsigned int flags);
    virtual bool AddTreeResource(unsigned long long treeRef);
    virtual bool RemoveTree(void* tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod();
    virtual void ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);

    bool IsAnimationLooping(unsigned int animId);
    void* GetNodeById(int id);
    void* GetOrientation(void* outQuat);
    void* GetPosition(void* outPosition);
    void* FindBlendCurve(int idA, int idB, void* treeA, void* treeB);
    bool SetBlendCurveById(int animId, void* curve, int fadeIn, void* extra);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
    void* FindTreeNameForClip(void* clipName);
    int GetNodeLengthById(int animId);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
    int pad1[(0x64 - 0x1C) / 4];
    StringList treeNames;
    int pad2[(0x80 - 0x74) / 4];
    RootMotion rootMotion;
    int pad3[(0x120 - 0xF0) / 4];
    ECBase::ECString currentAnimName;
    int currentAnimId;
    int nextAnimId;
    int previousAnimId;
    float speed;
    float blend;
    int pad4[(0x1D0 - 0x150) / 4];
    ECBase::ECString previousRootTree;
    ECBase::ECString currentRootTree;

    void PlayCurrentAnimation(float startOffset, bool startRootMotion);
};

// FUNCTION: 0x00A5F9C0
void AnimBase::PlayCurrentAnimation(float startOffset, bool startRootMotion)
{
    Vec4f pos;
    Vec4f orient;
    bool ok = false;
    bool looping = IsAnimationLooping(currentAnimId);
    ECBase::ECString* prevTree = &previousRootTree;
    ECBase::ECString* curTree = &currentRootTree;
    bool idChanged = currentAnimId != previousAnimId;
    bool notEqual = !curTree->EqualsNoCase(prevTree);
    if (looping == true && !idChanged && !notEqual) {
        return;
    }
    if (currentAnimName.size != 0) {
        ok = PlayAnimationByName(&currentAnimName, &currentRootTree, speed, startOffset, 1.0f, blend);
        if (startRootMotion && ok) {
            void* node = GetNodeById(currentAnimId);
            rootMotion.Start(node, GetPosition(&pos), GetOrientation(&orient), speed);
        }
    } else {
        PlayAnimationById(currentAnimId, speed, startOffset, 1.0f, blend, &currentRootTree, startRootMotion);
    }
    if (idChanged || notEqual) {
        void* curve = FindBlendCurve(previousAnimId, currentAnimId, prevTree, curTree);
        if (curve != 0) {
            SetBlendCurveById(previousAnimId, curve, 0, prevTree);
            SetBlendCurveById(currentAnimId, curve, 1, curTree);
            if (notEqual == true) {
                SetBlendCurve(prevTree, curve, false, 0);
                SetBlendCurve(curTree, curve, true, 0);
            }
        } else {
            if (treeNames.Contains(prevTree)) {
                SetWeightById(previousAnimId, 0.0f, blend, prevTree);
            }
            if (notEqual == true) {
                SetWeight(curTree, 1.0f, blend, 0);
                SetWeight(prevTree, 0.0f, blend, 0);
            }
        }
    }
    if (!looping) {
        BlendCurve* c2 = (BlendCurve*)FindBlendCurve(currentAnimId, nextAnimId, 0, 0);
        if (c2 != 0) {
            void* name = GdaTables::GetAnimName(currentAnimId, &ok);
            if (ok) {
                AnimModel* m = modelLods->currentModel;
                if (m != 0) {
                    ModelPart* part = m->vf4C();
                    if (part != 0) {
                        void* tree = FindTreeNameForClip(name);
                        if (tree != 0) {
                            float start = c2->start;
                            int len = GetNodeLengthById(currentAnimId);
                            float t = (float)len * 0.0010000000474974513 - start;
                            part->vf58(tree, name, t);
                        }
                    }
                }
            }
        }
    }
}
