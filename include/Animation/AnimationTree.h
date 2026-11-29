#pragma once

// Animation::AnimationTree, the loaded blend-tree definition (GFF4 data; one
// per tree name, registered in AnimationManager::trees, which hands out
// SynchSafePointer<AnimationTree>). 0x8C bytes, built by the constructors
// 0x00813300 (keeps the Resources it was read from) and 0x008133E0 (owns an
// XML-converted buffer); both call Load 0x00813140. Layout
// (dev/2026-11-24-cluster-AT.md lists the structs.csv rows):
//   +0x00 vftable 0x00B2665C  (CreateInstance, GetMemoryFootprint, deleting
//   destructor) +0x04 SynchSafePointerList<AnimationTree> (its own vftable
//   0x00B26644; the list base is the virtual base at +0x54,
//         vftable 0x00B26650)
//   +0x08 source      Resources the GFF was read from (0x00813300 assigns it;
//   GetMemoryFootprint adds its Size()) +0x0C ownedBuffer buffer the tree frees
//   (0x008133E0 stores it, ~AnimationTree deletes it) +0x10 nameBase    GFF
//   string base: node names are nameBase + 4 + offset (GetNodeName 0x00811F70)
//   +0x14 treeName     the tree's name string (a ReadStringPtr of field 0xFB6)
//   +0x18 nodes       the node records (GFF list 0xFB5, 7 words each; the
//   list's first word is the count) +0x1C nodeCount +0x20 clips       one
//   SynchSafePointer<ModelAnimation> per node (new[] in Load, delete[] in the
//   destructor) +0x24 nodeIndex   node name pointer -> node index (hash_map;
//   0x30 bytes with its two trailing words)
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Resources.h"
#include <hash_map>

namespace Animation
{
class ModelAnimation;

#pragma vtordisp(off)
class AnimationTree : public Multithreading::SynchSafePointerList<AnimationTree>
{
  public:
    // One node of the GFF list (0x1C bytes): name and clip-name offsets (-1 =
    // none), then fields not yet read; the word at +0x14 is the node's play count
    // (> 0 marks an entry active in CreateInstance).
    struct Node
    {
        int nameOffset;          // +0x00
        int clipOffset;          // +0x04
        int eventFlags;          // +0x08 (the flags ModelAnimationTree::Seek 0x00813B00
                                 // passes to Entry::FireEvents)
        int pad0C;               // +0x0C
        unsigned int firstChild; // +0x10 (CollectActiveClips 0x00814DA0: first child node)
        unsigned int count;      // +0x14
        unsigned int parent;     // +0x18 (CollectActiveClips 0x00814C31: ~0u at the root)
    };
    struct NodeIndex
    {
        stdext::hash_map<const wchar_t *, unsigned int> map;
        int unk28;
        int unk2C;
        NodeIndex() : unk28(0), unk2C(0)
        {
        }
    };

    AnimationTree(void *gff, const Resources &resources); // 0x00813300
    AnimationTree(void *gff, void *buffer);               // 0x008133E0
    virtual void *CreateInstance();                       // 0x00813510
    virtual void GetMemoryFootprint(unsigned int *bytes,
                                    unsigned int *other);                   // 0x00812030
    virtual ~AnimationTree();                                               // 0x00813030
    void *GetNodeName(unsigned int index);                                  // 0x00811F70
    void *GetNodeClipName(unsigned int index);                              // 0x00811FA0
    bool GetClipNames(ECBase::ECDynArray<unsigned int> *out);               // 0x00812830
    unsigned char GetNodesWithClips(ECBase::ECDynArray<unsigned int> &out); // 0x00812880
    bool GetNodeNames(ECBase::ECDynArray<void *> *out);                     // 0x008128E0
    void Load(void *gff);                                                   // 0x00813140

    Resources source;                                        // +0x08
    void *ownedBuffer;                                       // +0x0C
    int nameBase;                                            // +0x10
    const wchar_t *treeName;                                 // +0x14
    Node *nodes;                                             // +0x18
    unsigned int nodeCount;                                  // +0x1C
    Multithreading::SynchSafePointer<ModelAnimation> *clips; // +0x20
    NodeIndex nodeIndex;                                     // +0x24
};
} // namespace Animation

// sizeof from GetMemoryFootprint 0x00812030 (`*bytes + 0x8c`).
typedef char AnimationTree_size_is_0x8C[sizeof(Animation::AnimationTree) == 0x8C ? 1 : -1];
