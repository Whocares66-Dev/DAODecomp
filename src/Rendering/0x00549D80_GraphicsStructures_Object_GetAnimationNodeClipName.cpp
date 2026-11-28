// Candidate for 0x00549D80
// GraphicsStructures::Object::GetAnimationNodeClipName.

#include "Animation/AnimationTree.h" // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Animation
{
class AnimationTree;
}

namespace Multithreading
{
}

namespace Animation
{
class ModelAnimationTree
{
  public:
    virtual ~ModelAnimationTree();
    virtual void vf04();
    virtual Multithreading::SynchSafePointer<AnimationTree> GetTreeHandle();
    int FindEntryIndex(const void *nameKey);
};
} // namespace Animation

namespace GraphicsStructures
{
class Object
{
  public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual Animation::ModelAnimationTree *FindAnimationTree(void *treeName);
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
    virtual void *GetAnimationNodeClipName(void *treeName, void *nodeName);
};
} // namespace GraphicsStructures

// FUNCTION: 0x00549D80
void *GraphicsStructures::Object::GetAnimationNodeClipName(void *treeName, void *nodeName)
{
    void *result = 0;
    Animation::ModelAnimationTree *tree = FindAnimationTree(treeName);
    if (tree != 0)
    {
        Multithreading::SynchSafePointer<Animation::AnimationTree> ptr = tree->GetTreeHandle();
        void *nameKey;
        if (*(unsigned int *)((char *)nodeName + 0x18) >= 8)
            nameKey = *(void **)((char *)nodeName + 4);
        else
            nameKey = (char *)nodeName + 4;
        int index = ((Animation::ModelAnimationTree *)ptr.Get())->FindEntryIndex(nameKey);
        if (index != -1)
        {
            result = ((Animation::AnimationTree *)ptr.Get())->GetNodeClipName(index);
        }
    }
    return result;
}
