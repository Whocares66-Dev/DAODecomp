namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
    virtual ~ModelAnimationTree();
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
    virtual void* GetTreeHandle(void* out);
    virtual void* GetEntry(void* name);
    virtual bool SetWeight(void* node, float target, float blend);
    virtual bool SetWeightEased(void* name, float target, float blend);
    virtual bool SetWeightCurve(void* node, void* curve, bool fadeIn);
    virtual float GetWeightByName(const void* name);
    virtual bool SetNotifyTime(void* name, float seconds);
    virtual void Advance(double dt, bool fireEvents);
    virtual void UpdateWeights();
    virtual void GetTreeName();
    virtual bool PlayNode(void* node, float speed, float startTime);
    virtual bool StopNode(void* name);
    virtual bool SetSpeed(void* name, float speed);
    virtual bool Seek(void* name, float seconds, bool fireEvents);
    virtual float GetTime(void* name);
    virtual float GetClipLength(void* node);
    virtual bool IsAdditive(void* node, unsigned char* out);
    virtual bool IsOverride(void* node, unsigned char* out);
    virtual bool IsLooping(void* name, bool* looping);
    virtual void HasNode();
    virtual void CountClips();
    virtual void* GetClipNames(void* out);
    virtual void GetNodesWithClips();
    virtual void GetNodeNames();
    virtual bool BindClip(void* clipHandle, void* nodes, void* out);
    virtual void ClearClipIds();
    virtual int FindNode(const void* nameKey);
    virtual float GetWeight(int index);
    virtual bool IsActive(int index);
    virtual void DumpDebug(void* outLines);
    int pad0[5];
};
}

using namespace Animation;

// FUNCTION: 0x00813630
float ModelAnimationTree::GetWeightByName(const void* name)
{
    int index = FindNode(name);
    return GetWeight(index);
}
