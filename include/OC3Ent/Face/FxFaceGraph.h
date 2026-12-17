#pragma once
#include "OC3Ent/Face/FxObject.h"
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
    explicit FxFaceGraphNodeGroup(FxClass *type = 0, unsigned reserve = 0) : nodeType(type)
    {
        if (reserve)
        {
            nodes.data = AllocateArrayStorage<FxFaceGraphNode *>(reserve);
            nodes.capacity = reserve;
        }
    }

    FxClass *nodeType;                   // +0x00
    FxArray<FxFaceGraphNode *> nodes;    // +0x04
    bool AddNode(FxFaceGraphNode *node); // 0x00A15760
};

// FaceFX RTTI class inheriting OC3Ent::Face::FxObject (size 0x20, 4 vftable
// slots; scalar deleting dtor at slot 2, 0x00A167E0).
class FxFaceGraph : public FxObject
{
  public:
    static FxObject *CreateObject();        // 0x00A162A0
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
    unsigned FindNodeType(const FxClass *type) const
    {
        if (type)
        {
            unsigned count = entries.count;
            for (unsigned i = 0; i < count; ++i)
                if (entries.data[i].nodeType == type)
                    return i;
        }
        return ~0u;
    }
};
} // namespace Face
} // namespace OC3Ent
