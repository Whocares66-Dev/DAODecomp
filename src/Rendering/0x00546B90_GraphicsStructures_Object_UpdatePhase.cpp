namespace ECBase {
template<class T> class ECDynArray {
    int pad[4];
public:
    unsigned int GetSize();
};
}

namespace GraphicsStructures {
class ExportValue;

class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual void FindAnimationTree();
    virtual void AddAnimationTree();
    virtual void RemoveAnimationTree();
    virtual void PlayAnimationNode();
    virtual void StopAnimationNode();
    virtual void SetAnimationNodeSpeed();
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual void SeekAnimationNode();
    virtual void GetAnimationNodeTime();
    virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes();
    virtual void SetAnimationNodeWeight();
    virtual void SetAnimationNodeWeightEased();
    virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight();
    virtual void SetAnimationNodeNotifyTime();
    virtual void GetAnimationNodeClipName();
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase(double t, unsigned int phase);
    virtual void* GetCurrentScene();
    virtual void GetClipLength();
    virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride();
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
    virtual void vf7C();
    virtual void HasAnimationNode();
    virtual void AddDependent();
    virtual void RemoveDependent();
    virtual void SetApplyAnimationTrees();
    virtual void SetAnimationSpeed();
    virtual void IsVisible();
    virtual void TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual void CountPlayingAnimationEntries();
    virtual void GetScene();
    virtual void SetScene();
    virtual void vfAC();
    virtual void FindMaterialInstanceFromRoot(void* argument);
    virtual void FindMaterialInstancesByName();
    virtual void ShowBoundsBox();
    virtual void GetBoundingShapeObjects();
    virtual void UpdateControllers(double t);
    virtual void BuildClipLists(double t);
    virtual void UpdateTreeWeights();
    virtual void UpdateAnimationControllers(double t);
    virtual void UpdateBoundsBoxAndExports(double t);
    virtual void SetByte_0xEF();
    virtual void GetModelNameCopy();
    virtual void GetByte_0xEF();
    virtual void vfE0();
    virtual void GetMorphSafePointer();
    virtual void CacheSoundMaterial();
    virtual const void* GetHeadBaseNodeName();
    virtual const void* GetNeckNodeName();
    virtual void GetMouthBaseNodeName();
    virtual void IntersectTriggerSegment();
    virtual void FindMaterialInstanceByNodeName(void* node, void* argument);
private:
    int pad0[0x1d0 / 4];
    ECBase::ECDynArray<ExportValue> exportValues;
    int pad1[4];
    unsigned int unk1F4;
};
}

typedef void (__thiscall *PhaseFn)(void* self, double t);
typedef void (__thiscall *PlainFn)(void* self);

// FUNCTION: 0x00546B90
void GraphicsStructures::Object::UpdatePhase(double t, unsigned int phase)
{
    if (phase == 0) {
        unk1F4 = 0;
        return;
    }
    if (unk1F4 & phase) {
        return;
    }
    switch (phase) {
    case 0x100:
        ((PlainFn)(*(void***)this)[0xc8 / 4])(this);
        break;
    case 1:
        ((PhaseFn)(*(void***)this)[0xc0 / 4])(this, t);
        break;
    case 0x10:
        if (exportValues.GetSize() > 0) {
            ((PhaseFn)(*(void***)this)[0xcc / 4])(this, t);
        }
        break;
    case 0x1000:
        ((PhaseFn)(*(void***)this)[0xd0 / 4])(this, t);
        break;
    case 0x10000:
        if (exportValues.GetSize() > 0) {
            ((PhaseFn)(*(void***)this)[0xc4 / 4])(this, t);
        }
        break;
    }
    unk1F4 = unk1F4 | phase;
}
