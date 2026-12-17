#pragma once
// Graphics::IAnimatable: GraphicsStructures::Object's first base (at +0). Its
// own vftable 0x00AF80C4 is all pure; the slots are Object's primary table
// 0x00AF85DC slots 1-40, named by the address library, with the signatures
// their matched Object units compile to (dev/2026-11-23-objectnode-cluster.md).
// "void*" parameters are not settled yet.
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase
namespace Math
{
class Vector4f;
}
namespace Animation
{
class ModelAnimationTree;
class AnimationTree;
class AnimationTask;
} // namespace Animation
namespace GraphicsStructures
{
class ObjectNode;
class Dependency;
} // namespace GraphicsStructures
namespace Multithreading
{
template <class T> class SynchSafePointer;
}

namespace Graphics
{
class IAnimatable
{
  public:
    virtual ~IAnimatable()
    {
    } // slot  0
    virtual void vfunction1(void *array) = 0;                 // slot  1, 0x005494F0
    virtual Animation::AnimationTask *GetAnimationTask() = 0; // slot  2, 0x0054F660 (returns Object +0x2A4;
                                                              // UpdateAnimationNow 0x00549600 calls its Execute)
    virtual void UpdateAnimationNow() = 0;                    // slot  3, 0x00549600
    virtual GraphicsStructures::ObjectNode *FindNodeByName(const ECBase::ECString *name) = 0; // slot  4, 0x005426A0
    virtual Animation::ModelAnimationTree *FindAnimationTree(
        const ECBase::ECString &treeName) = 0; // slot  5, 0x005485E0 (by reference: AddAnimationTree
                                               // 0x0054D230 builds a temporary ECString and passes
                                               // its address with lea)
    virtual bool AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree>
                                      animationTree) = 0; // slot  6, 0x0054D230 (by value, ret 8: tests its
                                                          // target, Get, CreateInstance)
    virtual bool RemoveAnimationTree(const ECBase::ECString *treeName) = 0; // slot  7, 0x0054D320
    virtual bool PlayAnimationNode(ECBase::ECString *treeName, ECBase::ECString *nodeName, float speed,
                                   float startTime) = 0; // slot  8, 0x005486C0
    virtual bool StopAnimationNode(const ECBase::ECString *treeName,
                                   const ECBase::ECString &nodeName) = 0; // slot  9, 0x00546EB0
    virtual bool SetAnimationNodeSpeed(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                       float speed) = 0;                   // slot 10, 0x00546F00
    virtual void SetAnimationScale(float scale) = 0;                       // slot 11, 0x00542680
    virtual void SetAnimationScaleVector(const Math::Vector4f *scale) = 0; // slot 12, 0x0054F7C0
    virtual int *GetAnimationScaleVector() = 0;                            // slot 13, 0x0054F7E0
    virtual bool SeekAnimationNode(const ECBase::ECString *treeName, const ECBase::ECString *nodeName, float time,
                                   bool flag) = 0; // slot 14, 0x00546F40
    virtual float GetAnimationNodeTime(const ECBase::ECString *treeName,
                                       const ECBase::ECString *nodeName) = 0; // slot 15, 0x00546F90
    virtual bool PlayAnimationNodes(ECBase::ECString *treeName, ECBase::ECDynArray<ECBase::ECString> *nodeNames,
                                    float speed,
                                    float startTime) = 0; // slot 16, 0x00548730 (ret 0x10)
    virtual bool StopAnimationNodes(const ECBase::ECString *treeName,
                                    const ECBase::ECDynArray<ECBase::ECString> *nodeNames) = 0; // slot 17, 0x00546FD0
    virtual bool SetAnimationNodeWeight(const ECBase::ECString *treeName, const ECBase::ECString &nodeName,
                                        float weight,
                                        float second) = 0; // slot 18, 0x00547090
    virtual bool SetAnimationNodeWeightEased(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                             float weight,
                                             float second) = 0; // slot 19, 0x005470E0
    virtual bool SetAnimationNodeWeightCurve(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                             float *a,
                                             bool b) = 0; // slot 20, 0x00547130
    virtual float GetAnimationNodeWeight(const ECBase::ECString *treeName,
                                         const ECBase::ECString &nodeName) = 0; // slot 21, 0x005471C0
    virtual bool SetAnimationNodeNotifyTime(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                            float time) = 0; // slot 22, 0x00547170
    virtual const wchar_t *GetAnimationNodeClipName(const ECBase::ECString *treeName,
                                                    const ECBase::ECString *nodeName) = 0; // slot 23, 0x00549D80
    virtual void RemoveAllAnimationTrees() = 0;                                            // slot 24, 0x0054D4A0
    virtual void UpdatePhase(double t,
                             unsigned int phase) = 0;          // slot 25, 0x00546B90
    virtual GraphicsStructures::ObjectNode *GetRootNode() = 0; // slot 26, 0x0052AE60 (rootNode)
    virtual float GetClipLength(const ECBase::ECString *name,
                                const ECBase::ECString *param) = 0; // slot 27, 0x00547210
    virtual bool IsAnimationNodeAdditive(const ECBase::ECString *clipName,
                                         const ECBase::ECString *treeName) = 0; // slot 28, 0x005472E0
    virtual bool IsAnimationNodeOverride(const ECBase::ECString *clipName,
                                         const ECBase::ECString *treeName) = 0; // slot 29, 0x005473C0
    virtual unsigned char IsAnimationNodeLooping(
        const ECBase::ECString *clipName,
        const ECBase::ECString *treeName) = 0; // slot 30, 0x005474A0 (not bool:
                                               // AnimBase::IsAnimationLooping 0x00A5E99C
                                               // tests al and setne; it returns a byte local)
    virtual unsigned int slot31() = 0;         // slot 31, 0x004431A0 (unk30)
    virtual bool HasAnimationNode(const ECBase::ECString &treeName,
                                  const ECBase::ECString &nodeName) = 0; // slot 32, 0x00546C50
    virtual void AddDependent(
        GraphicsStructures::Dependency *dependency) = 0; // slot 33, 0x0054DCA0 (push_back on
                                                         // Object::dependents, ECDynArray<Dependency*>
                                                         // +0x264; Dependency::Initialize 0x00568BB0 passes
                                                         // itself)
    virtual void RemoveDependent(GraphicsStructures::Dependency *dependency) = 0; // slot 34, 0x0054A2B0
    virtual void SetApplyAnimationTrees(bool value) = 0;                          // slot 35, 0x0054F6D0
    virtual void SetAnimationSpeed(double speed) = 0;                             // slot 36, 0x0054F830
    virtual bool IsVisible() = 0;                                                 // slot 37, 0x0054F6B0
    virtual bool TakeNewOrSwappedFlag() = 0;                                      // slot 38, 0x00542A70
    virtual void ResetHeadBaseNodeToRest() = 0;     // slot 39, 0x00543410 (signature not settled)
    virtual int CountPlayingAnimationEntries() = 0; // slot 40, 0x00546A70
};
} // namespace Graphics
