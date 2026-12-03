#pragma once

#include <stddef.h>
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/TreeNode.h"

namespace Fesl
{

// Red-black tree of FeslUnknown_004424B0 keys, embedded at +0xE0 in
// the object initialized by 0x00443450. The sentinel is at +0x04,
// its root link at +0x0C, and the node count at +0x14.
class FeslUnknown_00442250
{
  public:
    FeslUnknown_00442250(const FeslUnknown_00442250 &other); // 0x004434C0
    __forceinline ~FeslUnknown_00442250()
    {
        FUN_00442330(sentinel.mpNodeParent);
    }
    __forceinline const FeslTreeNode *EndNode() const
    {
        return &sentinel;
    }
    __forceinline unsigned Count() const
    {
        return count;
    }

    struct Node : FeslTreeNode
    {
        FeslUnknown_004424B0 value;
    };

    struct Iterator
    {
        explicit __forceinline Iterator(FeslTreeNode *node) : node(node)
        {
        }
        FeslTreeNode *node;
    };

    struct InsertResult
    {
        __forceinline InsertResult(FeslTreeNode *node, bool inserted) : node(node), inserted(inserted)
        {
        }

        FeslTreeNode *node;
        bool inserted;
    };

    Iterator FUN_00442250(const FeslUnknown_004424B0 &key); // 0x00442250
    InsertResult FUN_00442400(const FeslUnknown_004424B0 &key,
                              int unused);                              // 0x00442400
    FeslUnknown_00442250 &operator=(const FeslUnknown_00442250 &other); // 0x004433C0
    int FUN_00442E80(const FeslUnknown_004424B0 &key);                  // 0x00442E80

  private:
    void FUN_00442330(FeslTreeNode *root); // 0x00442330
    Iterator FUN_00442370(FeslTreeNode *parent, const FeslUnknown_004424B0 &key,
                          bool forceRight); // 0x00442370
    FeslTreeNode *FUN_00442EE0(FeslTreeNode *source,
                               FeslTreeNode *parent); // 0x00442EE0

    unsigned : 32;
    FeslTreeNode sentinel;
    unsigned count;
    ContainerAllocator allocator;
};

typedef char FeslUnknown_00442250_node_value_offset[offsetof(FeslUnknown_00442250::Node, value) == 0x10 ? 1 : -1];
typedef char FeslUnknown_00442250_node_size[sizeof(FeslUnknown_00442250::Node) == 0x28 ? 1 : -1];
typedef char FeslUnknown_00442250_size[sizeof(FeslUnknown_00442250) == 0x1C ? 1 : -1];

} // namespace Fesl
