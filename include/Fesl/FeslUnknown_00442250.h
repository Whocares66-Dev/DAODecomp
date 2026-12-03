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
class UserKeySet
{
  public:
    __forceinline UserKeySet(const ContainerAllocator &alloc = ContainerAllocator("EASTL set"))
        : sentinel(), count(0), allocator(alloc)
    {
        sentinel.mpNodeLeft = &sentinel;
        sentinel.mpNodeRight = &sentinel;
        sentinel.mpNodeParent = 0;
        sentinel.mColor = 0;
        count = 0;
    }
    UserKeySet(const UserKeySet &other); // 0x004434C0
    __forceinline ~UserKeySet()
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
        UserKey value;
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

    Iterator Find(const UserKey &key); // 0x00442250
    InsertResult Insert(const UserKey &key,
                        int unused);                // 0x00442400
    UserKeySet &operator=(const UserKeySet &other); // 0x004433C0
    int Erase(const UserKey &key);                  // 0x00442E80

  private:
    void FUN_00442330(FeslTreeNode *root); // 0x00442330
    Iterator FUN_00442370(FeslTreeNode *parent, const UserKey &key,
                          bool forceRight); // 0x00442370
    FeslTreeNode *FUN_00442EE0(FeslTreeNode *source,
                               FeslTreeNode *parent); // 0x00442EE0

    unsigned : 32;
    FeslTreeNode sentinel;
    unsigned count;
    ContainerAllocator allocator;
};

typedef char FeslUnknown_00442250_node_value_offset[offsetof(UserKeySet::Node, value) == 0x10 ? 1 : -1];
typedef char FeslUnknown_00442250_node_size[sizeof(UserKeySet::Node) == 0x28 ? 1 : -1];
typedef char FeslUnknown_00442250_size[sizeof(UserKeySet) == 0x1C ? 1 : -1];

} // namespace Fesl
