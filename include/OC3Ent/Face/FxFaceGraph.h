#pragma once
#include <stddef.h>
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxHashTable.h"

namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNode;
class FxArchive;

struct FxFaceGraphNodeGroup
{
    explicit __forceinline FxFaceGraphNodeGroup(FxClass *type = 0, unsigned reserve = 0) : nodeType(type)
    {
        if (reserve)
        {
            nodes.data = static_cast<FxFaceGraphNode **>(FxAlloc(reserve * sizeof(*nodes.data)));
            nodes.capacity = reserve;
        }
    }

    FxClass *nodeType;
    FxFaceGraphNodeGroup(const FxFaceGraphNodeGroup &);
    FxArray<FxFaceGraphNode *> nodes;
    void Clear();                        // 0x00A15730
    bool AddNode(FxFaceGraphNode *node); // 0x00A15760
};

struct FxFaceGraphNodeHashEntry
{
    __forceinline FxFaceGraphNodeHashEntry()
    {
    }
    __forceinline FxFaceGraphNodeHashEntry(const FxString &s, FxFaceGraphNode *const &n)
        : name(s, FxString::CopyBuffer()), node(n)
    {
    }
    FxString name;
    FxFaceGraphNode *node;
};

template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry);

struct FxFaceGraphNodeHash : public FxHashTable
{
    unsigned count;
    unsigned removed;
    unsigned collisions;
    unsigned hits;
    FxArray<FxFaceGraphNodeHashEntry> buckets[2048];
    ~FxFaceGraphNodeHash();                        // 0x00A1B900
    FxFaceGraphNodeHash();                         // 0x00A16270
    bool Insert(const char *, FxFaceGraphNode **); // 0x00A16010
};

// FaceFX RTTI class inheriting OC3Ent::Face::FxObject (size 0x20, 4 vftable
// slots; scalar deleting dtor at slot 2, 0x00A167E0).
class FxFaceGraph : public FxObject
{
  public:
    static FxClass *ConstructClassDesc();   // 0x00A16310
    virtual FxClass *vf00();                // 0x00A166D0
    virtual void vf04();                    // 0x00A166F0
    FxFaceGraph();                          // 0x00A16150
    virtual ~FxFaceGraph();                 // body 0x00A16710, deleting 0x00A167E0
    virtual void Serialize(FxArchive &arc); // 0x00A16450

    void RegisterNodeType(FxFaceGraphNode *node); // 0x00A15F20
    void Clear();                                 // 0x00A163A0
    void Relink(bool clear);                      // 0x00A15860
    void RebuildNodeGroups(bool clear);           // 0x00A161B0
    int FindNodeTypeIndex(FxClass *key);          // 0x00A15690

    FxArray<FxFaceGraphNode *> nodes;      // +0x04
    FxFaceGraphNodeHash *hash;             // +0x10
    FxArray<FxFaceGraphNodeGroup> entries; // +0x14

  private:
    __forceinline unsigned FindNodeType(const FxClass *type) const
    {
        if (type)
        {
            unsigned count = entries.count;
            for (unsigned i = 0; i < count; ++i)
                if (entries.data[i].nodeType == type)
                    return i;
        }
        return -1;
    }
};
typedef char FxFaceGraph_size[sizeof(FxFaceGraph) == 0x20 ? 1 : -1];
} // namespace Face
} // namespace OC3Ent
