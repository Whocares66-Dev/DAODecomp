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
#include "ECBase/ECHashMap.h"
#include <hash_map>
namespace Gff4 { class StructReader; }
namespace Animation { class ModelAnimationTree; }

namespace Animation
{
class ModelAnimation;

#pragma vtordisp(off)
class AnimationTree : public Multithreading::SynchSafePointerList<AnimationTree>
{
  public:
    // One node of the GFF list (0x1C bytes): name and clip-name offsets (-1 =
    // none), playbackFlags (bit 0 = NoLoop / plays once), startWeight (written
    // by AnimationTreeBuilder, never read by engine), firstChild, childCount
    // (GFF field 0xFBD; CreateInstance starts interior nodes with childCount > 0
    // alive at weight 1), and parent (~0u at root).
    struct Node
    {
        int nameOffset;          // +0x00
        int clipOffset;          // +0x04
        int playbackFlags;       // +0x08 (from XML NoLoop: bit 0 = plays once; IsLooping /
                                 // RetireIfFinished / Advance / Seek->FireEvents)
        int startWeight;         // +0x0C (written by AnimationTreeBuilder, never read by engine)
        unsigned int firstChild; // +0x10 (CollectActiveClips 0x00814DA0: first child node)
        unsigned int childCount; // +0x14 (GFF field 0xFBD: number of child nodes; > 0 in CreateInstance)
        unsigned int parent;     // +0x18 (CollectActiveClips 0x00814C31: ~0u at the root)
    };
    // Node name -> node index: an ECHashMap keyed by the name string (its insert
    // 0x00812940 and lower_bound 0x005AB940 hash with Crc32Wide, i.e.
    // ECHashParams<const wchar_t*>); the defaults at +0x28/+0x2C are 0.
    class NodeIndex : public ECBase::ECHashMap<const wchar_t *, unsigned int>
    {
      public:
        // 0x005ABAF0 (one COMDAT with DependencyList::FindDependency): the
        // position of key and whether it was found. FindEntryIndex 0x00812320
        // sees only this declaration (it copies the result out through the
        // returned pointer).
        Cursor FindCursor(const wchar_t *const &key);
    };

    AnimationTree(Gff4::StructReader *gff, const Resources &resources); // 0x00813300
    AnimationTree(Gff4::StructReader *gff, void *buffer);               // 0x008133E0
    virtual Animation::ModelAnimationTree *CreateInstance();                       // 0x00813510
    virtual void GetMemoryFootprint(unsigned int *bytes,
                                    unsigned int *other);                   // 0x00812030
    virtual ~AnimationTree();                                               // 0x00813030
    wchar_t *GetNodeName(unsigned int index);                                  // 0x00811F70
    wchar_t *GetNodeClipName(unsigned int index);                              // 0x00811FA0
    bool GetClipNames(ECBase::ECDynArray<unsigned int> *out);               // 0x00812830
    unsigned char GetNodesWithClips(ECBase::ECDynArray<unsigned int> &out); // 0x00812880
    bool GetNodeNames(ECBase::ECDynArray<const wchar_t *> *out);            // 0x008128E0
    void Load(Gff4::StructReader *gff);                                                   // 0x00813140
    // The node's index, or -1 when no node has this name.
    int FindEntryIndex(const wchar_t *name); // 0x00812320

    Resources source;                                        // +0x08
    void *ownedBuffer;                                       // +0x0C
    char *nameBase;                                           // +0x10
    const wchar_t *treeName;                                 // +0x14
    Node *nodes;                                             // +0x18
    unsigned int nodeCount;                                  // +0x1C
    Multithreading::SynchSafePointer<ModelAnimation> *clips; // +0x20
    NodeIndex nodeIndex;                                     // +0x24
};
} // namespace Animation

// sizeof from GetMemoryFootprint 0x00812030 (`*bytes + 0x8c`).
typedef char AnimationTree_size_is_0x8C[sizeof(Animation::AnimationTree) == 0x8C ? 1 : -1];
