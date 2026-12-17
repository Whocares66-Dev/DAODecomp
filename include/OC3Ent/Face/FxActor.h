#pragma once
// OC3Ent::Face::FxActor: 0x60A4 bytes (from FxClass registration at
// 0x00A0B410). Base: FxNamedObject (RTTI: FxNamedObject, FxObject,
// FxUseAllocator). Vftable 0x00B572CC: slot 0 0x00A0B520, slot 1 0x00A0B540,
// slot 2 0x00A0B4A0 (scalar deleting dtor), slot 3 0x00A0AD00 (Serialize). The
// actor list (0x00C4BD40) is an FxList<FxActor*>* (FindActor 0x00A0A6B0,
// AddActor 0x00A0A760, RemoveActor 0x00A0AAF0).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxList.h"
#include "OC3Ent/Face/FxMasterBoneList.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxAnimGroupNode.h"
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxPhonemeMap.h"

namespace OC3Ent
{
namespace Face
{

typedef FxList<FxActorInstance *> FxActorInstanceList;

// The list of mounted anim groups: FxAnimGroupNode elements (0x1C bytes) whose
// sentinel is built by FxAnimGroupNode::Construct 0x0084E900
// (FxActor::MountAnimSet 0x00A0A930, FxActor::UnmountAnimSet 0x00A0B1D0).
template <> class FxList<FxAnimGroup>
{
  public:
    struct Iterator
    {
        FxAnimGroupNode *node;
        Iterator(FxAnimGroupNode *n) : node(n)
        {
        }
    };

    FxAnimGroupNode *head; // +0x0
    unsigned int count;    // +0x4

    // Inlined: FxActor::FxActor 0x00A0AF20 zeroes +0x6078 and +0x607C.
    FxList() : head(0), count(0)
    {
    }

    FxAnimGroupNode *GetHead()
    {
        if (!head)
        {
            head = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(*head)));
            FxAnimGroupNode::Construct(head);
            head->next = head;
            head->prev = head;
        }
        return head;
    }

    void Clear();                                              // 0x00A0A8D0
    Iterator Insert(const FxAnimGroup &element, Iterator pos); // 0x00A0A4F0
    void Remove(Iterator pos);
    ~FxList()
    {
        Clear();
        if (head)
        {
            head->~FxAnimGroupNode();
            FxFree(head, sizeof(*head));
            head = 0;
        }
    }
};

typedef FxList<FxAnimGroup> FxAnimGroupList;

class FxArchive;
class FxAnimSet;

class FxActor : public FxNamedObject
{
  public:
    static FxObject *CreateObject();      // 0x00A0B3A0
    static FxClass *ConstructClassDesc(); // 0x00A0B410
    static void Startup();                // 0x00A0A210
    static void Shutdown();               // 0x00A0B4D0
    static void RemoveAllActors();        // 0x00A0A7A0
    char unk8;                            // +0x08
    char unk9;                            // +0x09
    char padA[2];                         // +0x0A
    FxMasterBoneList bones;               // +0x0C
    FxFaceGraph graph;                    // +0x1C
    FxCompiledFaceGraph compiled;         // +0x3C
    FxAnimGroup defaultGroup;             // +0x6058
    FxArray<FxAnimGroup> animGroups;      // +0x606C
    FxAnimGroupList animGroupList;        // +0x6078
    FxActorInstanceList instances;        // +0x6080
    FxPhonemeMap phonemeMap;              // +0x6088

    static FxActor *FindActor(const FxName &name);            // 0x00A0A6B0
    static bool AddActor(FxActor *actor);                     // 0x00A0A760
    void AddInstance(FxActorInstance *instance);              // 0x00A0ABB0
    void RemoveInstance(FxActorInstance *instance);           // 0x00A0AC30
    void CompileFaceGraph();                                  // 0x00A0A600
    bool MountAnimSet(const FxAnimSet &animSet, int *result); // 0x00A0A930
    // The index of the named anim group: 0 the default group, 1..numGroups the
    // array, then the mounted list.
    __forceinline unsigned int FindAnimGroupIndex(const FxName &name, unsigned int numGroups)
    {
        FxAnimGroupNode *it = animGroupList.GetHead()->next;
        FxAnimGroupNode *end = animGroupList.GetHead();
        unsigned int i = 0;
        for (; it != end; it = it->next, ++i)
            if (it->group.name == name)
                return numGroups + i + 1;
        for (i = 0; i < numGroups; ++i)
            if (animGroups[i].name == name)
                return i + 1;
        if (defaultGroup.name == name)
            return 0;
        return ~0u;
    }

    __forceinline FxAnimGroup *GetAnimGroup(unsigned index)
    {
        unsigned count = animGroups.count;
        FxAnimGroup *group;
        if (index == 0)
        {
            group = &defaultGroup;
        }
        else if (index <= count)
        {
            group = &animGroups.data[index - 1];
        }
        else
        {
            index -= count + 1;
            FxAnimGroupNode *node = animGroupList.GetHead();
            node = node->next;
            for (unsigned i = index; i; --i)
                node = node->next;
            group = &node->group;
        }
        return group;
    }

    static __forceinline unsigned FindAnimIndex(FxAnimGroup &group, const FxName &animation)
    {
        const unsigned count = group.anims.count;
        for (unsigned index = 0; index < count; ++index)
        {
            FxAnim &candidate = group.anims[index];
            if (candidate.name == animation)
                return index;
        }
        return ~0u;
    }

    __forceinline FxAnim *FindAnim(const FxName &animation, const FxName &group)
    {
        const unsigned groupIndex = FindAnimGroupIndex(group, animGroups.count);
        if (groupIndex == ~0u)
            return 0;
        FxAnimGroup *animGroup = GetAnimGroup(groupIndex);
        const unsigned index = FindAnimIndex(*animGroup, animation);
        if (index != ~0u)
            return &animGroup->anims[index];
        return 0;
    }

    static bool RemoveActor(FxActor *actor);                         // 0x00A0AAF0
    FxActor();                                                       // 0x00A0AF20
    virtual FxClass *vf00();                                         // 0x00A0B520
    virtual void vf04();                                             // 0x00A0B540
    virtual ~FxActor();                                              // body 0x00A0B010, deleting 0x00A0B4A0
    virtual void Serialize(FxArchive &arc);                          // 0x00A0AD00
    bool UnmountAnimSet(const FxName &name, bool stop, int *result); // 0x00A0B1D0

    static FxList<FxActor *> *actorList; // 0x00C4BD40
    static bool deleteRemovedActors;     // 0x00C1B9C8: RemoveActor frees the actor when set
    static FxName defaultActorName;      // 0x00C4BD48: the name FxActor::FxActor gives
                                         // a new actor
};

} // namespace Face
} // namespace OC3Ent
