#pragma once

#include <vector>
#include "Animation/IModelAnimationTree.h"
#include "Multithreading/SynchSafePointer.h"
#include "Animation/WeightTween.h"
#include "ECBase/ECDynArray.h"
namespace ECBase { class ECString; }
namespace GraphicsStructures { class ExportValue; }

namespace Math
{
class Vector4f;
}

namespace GraphicsStructures
{
class Object;
}
namespace Animation
{

class AnimationTree;
struct BlendNode;
// the node vector Object::BuildClipLists 0x0054D4B0 passes to both
// CollectActiveClips and AppendCachedRoot is Object::blendNodes
typedef BlendNode BlendTreeNode;
struct ClipContribution;

// vftable 0x00B26674 (32 slots, slot 0 the scalar deleting destructor),
// constructor 0x00815070, size 0x60.
class ModelAnimationTree : public IModelAnimationTree
{
  public:
    // 0x34 bytes
    class Entry : public Multithreading::SynchSafePointer<int>
    {
      public:
        // 0x0054E7E0; the default is the array's out-of-range element (initializer 0x00ACF740: false, 1.0f)
        Entry(bool flag = false, float time = 1.0f);
        Entry(const Entry &other);                              // 0x00811F00
        ~Entry();                                               // 0x00811E30
        Entry &operator=(const Entry &other);                   // 0x00811E90
        unsigned short GetPlayhead();                           // 0x00811BD0
        void Advance(double dt, unsigned int flags);            // 0x00811BE0
        void RetireIfFinished(GraphicsStructures::Object *model, unsigned int flags); // 0x00811C70
        float GetClipLength();                                  // 0x00811CE0
        void FireEvents(void *sink, const wchar_t *nodeName, unsigned int flags,
                        double dt);           // 0x00811D10
        void SetTime(float *seconds);         // 0x00813670
        void SetPreviousTime(float *seconds); // 0x008136C0

        WeightTween tween;
        float rate;
        float notifyTime;
        int eventIndex;
        unsigned short clipId;
        unsigned short playhead;
        unsigned int previousTime : 16;
        unsigned int alive : 8;
    };

    class EntryVector : public std::vector<Entry>
    {
      public:
        EntryVector(unsigned int n); // 0x00814FF0
        Entry *Back();               // 0x008143F0
    };

    ModelAnimationTree();                                    // 0x00815070
    virtual ~ModelAnimationTree();                           // slot 0
    virtual void GetMemoryFootprint(int *bytes, int *other); // slot 1, 0x00814160
    virtual void *GetTreeHandle(void *out);                  // slot 2, 0x00814FD0
    virtual void *GetEntry(const wchar_t *name);                      // slot 3, 0x00814080
    virtual bool SetWeight(const wchar_t *node, float target,
                           float blend); // slot 4, 0x00813740
    virtual bool SetWeightEased(const wchar_t *name, float target,
                                float blend); // slot 5, 0x008137E0
    virtual bool SetWeightCurve(const wchar_t *node, float *curve,
                                bool fadeIn);              // slot 6, 0x00813860
    virtual float GetWeightByName(const wchar_t *name);       // slot 7, 0x00813630
    virtual bool SetNotifyTime(const wchar_t *name, float seconds); // slot 8, 0x008138D0
    virtual void Advance(double dt, bool fireEvents);      // slot 9, 0x00814260
    virtual void UpdateWeights();                          // slot 10, 0x00814340
    virtual const wchar_t *GetTreeName();                             // slot 11, 0x00813710
    virtual bool PlayNode(const wchar_t *node, float speed,
                          float startTime);         // slot 12, 0x00813D70
    virtual bool StopNode(const wchar_t *name);              // slot 13, 0x00813A00
    virtual bool SetSpeed(const wchar_t *name, float speed); // slot 14, 0x00813A80
    virtual bool Seek(const wchar_t *name, float seconds,
                      bool fireEvents);      // slot 15, 0x00813B00
    virtual float GetTime(const wchar_t *name);       // slot 16, 0x00813C10
    virtual float GetClipLength(const wchar_t *node); // slot 17, 0x00813E60
    virtual bool IsAdditive(const wchar_t *node,
                            unsigned char *out); // slot 18, 0x00813EE0
    virtual bool IsOverride(const wchar_t *node,
                            unsigned char *out);              // slot 19, 0x00813F70
    virtual bool IsLooping(const wchar_t *name, bool *looping);        // slot 20, 0x00813CA0
    virtual bool HasNode(const wchar_t *nameKey);                // slot 21, 0x00813650
    virtual int CountClips();                                 // slot 22, 0x00814000
    virtual bool GetClipNames(ECBase::ECDynArray<unsigned int> *out);                     // slot 23, 0x00813D10
    virtual unsigned char GetNodesWithClips(ECBase::ECDynArray<unsigned int> *outVector); // slot 24, 0x00813CF0
    virtual void GetNodeNames(void *outVector);               // slot 25, 0x00813D30
    virtual bool BindClip(void *clipHandle, ECBase::ECDynArray<GraphicsStructures::ExportValue> *nodes,
                          void *out);          // slot 26, 0x00813D50
    virtual void ClearClipIds();               // slot 27, 0x008140E0
    virtual int FindNode(const wchar_t *nameKey); // slot 28, 0x00813720
    virtual float GetWeight(int index);        // slot 29, 0x00813950
    virtual unsigned char IsActive(int index); // slot 30, 0x008139B0
    virtual void DumpDebug(ECBase::ECDynArray<ECBase::ECString> *outLines);    // slot 31, 0x00814710

    void ResizeEntries(unsigned int count);                         // 0x008134B0
    void EntryRange(void **begin, void **end);                      // 0x008141B0
    bool AppendCachedRoot(std::vector<BlendTreeNode> *normalNodes); // 0x00814FA0
    void CollectActiveClips(ECBase::ECDynArray<BlendTreeNode> *nodes,
                            ECBase::ECDynArray<ClipContribution> *overrideClips,
                            ECBase::ECDynArray<ClipContribution> *additiveClips,
                            Math::Vector4f *scale); // 0x008149D0

    GraphicsStructures::Object * model;                                                      // +0x04 (GraphicsStructures::Object*)
    Multithreading::SynchSafePointer<AnimationTree> treeDefinition; // +0x08
    EntryVector entries;                                            // +0x10
    int cachedRootPrefix[9];                                        // +0x20
    float weight;                                                   // +0x44
    int unk48[2];                                                   // +0x48
    ECBase::ECDynArray<unsigned int> activeNodeIndices;             // +0x50
};

} // namespace Animation
