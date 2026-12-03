#include "Animation/AnimationTree.h"
#include "Animation/AnimationManager.h"
#include "Animation/ModelAnimationTree.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/ListReader.h"   // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Animation/WeightTween.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

extern int DAT_00c313c4;

namespace Multithreading
{
}

namespace Gff4
{
}

namespace Gff4
{
void *ReadStringPtrAt(void *base, int offset);
}

__declspec(noinline) inline void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        int *p = (int *)image;
        int *base = (int *)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int *)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void **)defaultValue;
}

__declspec(noinline) void *Gff4::StructReader::ReadList(void *field, void *valueRef)
{
    Gff4::ListReader *out = (Gff4::ListReader *)field;
    if (valueRef != 0)
    {
        int idx = *(int *)(dataPtr + ((Gff4::Field *)valueRef)->unk08);
        if (idx != -1)
        {
            unsigned int count = (unsigned short)((Gff4::Field *)valueRef)->typeWord;
            unsigned int *img = (unsigned int *)image;
            unsigned int size = imageSize;
            out->listAddress = (unsigned int)img + idx + ((Gff4::ImageHeader *)img)->dataBase;
            out->elementType = count;
            out->imageAddress = (unsigned int)img;
            out->imageSize = size;
            return field;
        }
    }
    out->listAddress = 0;
    out->imageAddress = 0;
    out->imageSize = 0;
    out->elementType = (unsigned int)-1;
    return field;
}

namespace Animation
{
#pragma vtordisp(off)
}

// From src/Animation/0x00811F70_Animation_AnimationTree_GetNodeName.cpp
// FUNCTION: 0x00811F70
void *Animation::AnimationTree::GetNodeName(unsigned int index)
{
    int value = ((int *)nodes)[index * 7];
    if (value == -1)
    {
        return 0;
    }
    return (char *)nameBase + 4 + value;
}

// From src/Animation/0x00811FA0_Animation_AnimationTree_GetNodeClipName.cpp
// FUNCTION: 0x00811FA0
void *Animation::AnimationTree::GetNodeClipName(unsigned int index)
{
    int value = ((int *)nodes)[index * 7 + 1];
    if (value == -1)
    {
        return 0;
    }
    return (char *)nameBase + 4 + value;
}

// From src/Animation/0x00812030_Animation_AnimationTree_GetMemoryFootprint.cpp
// FUNCTION: 0x00812030
void Animation::AnimationTree::GetMemoryFootprint(unsigned int *bytes, unsigned int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x8c;
    *bytes = *bytes + nodeCount * 8;
    if (source.resource != 0)
    {
        *bytes = *bytes + source.Size();
    }
}

// From src/Animation/0x00812830_Animation_AnimationTree_GetClipNames.cpp
// FUNCTION: 0x00812320
int Animation::AnimationTree::FindEntryIndex(const wchar_t *name)
{
    std::pair<NodeIndex::const_iterator, bool> found = nodeIndex.FindCursor(name);
    if (found.second)
        return found.first->second;
    return -1;
}

// FUNCTION: 0x00812830
bool Animation::AnimationTree::GetClipNames(ECBase::ECDynArray<unsigned int> *outVector)
{
    outVector->ReserveIfAboveSize(nodeCount);
    unsigned int index = 0;
    if (nodeCount > index)
    {
        do
        {
            void *name = GetNodeClipName(index);
            if (name != 0)
            {
                outVector->push_back(*(unsigned int *)&name);
            }
            index = index + 1;
        } while (index < nodeCount);
    }
    return true;
}

// From src/Animation/0x00812880_Animation_AnimationTree_GetNodesWithClips.cpp
// FUNCTION: 0x00812880
unsigned char Animation::AnimationTree::GetNodesWithClips(ECBase::ECDynArray<unsigned int> &outVector)
{
    unsigned int i;
    unsigned int n = nodeCount;
    if (n > 0)
    {
        outVector.ReserveIfAboveSize(n);
    }
    i = 0;
    if (nodeCount > 0)
    {
        do
        {
            void *clip = GetNodeClipName(i);
            if (clip != 0)
            {
                unsigned int name = (unsigned int)GetNodeName(i);
                outVector.push_back(name);
            }
            i = i + 1;
        } while (i < nodeCount);
    }
    return 1;
}

// The exe calls vector<void*>::resize(count) out of line (0x005AE960).
template __declspec(noinline) void std::vector<void *>::resize(unsigned int);

// From src/Animation/0x008128E0_Animation_AnimationTree_GetNodeNames.cpp
// FUNCTION: 0x008128E0
bool Animation::AnimationTree::GetNodeNames(ECBase::ECDynArray<void *> *outVector)
{
    outVector->resize(nodeCount);
    for (unsigned int index = 0; index < nodeCount; ++index)
    {
        void **dst = &(*outVector)[index];
        void *n = GetNodeName(index);
        *dst = n;
    }
    return true;
}

// FUNCTION: 0x00812320
int Animation::AnimationTree::FindEntryIndex(const wchar_t *name)
{
    std::pair<NodeIndex::const_iterator, bool> cursor = nodeIndex.FindCursor(name);
    if (cursor.second)
        return cursor.first->second;
    return -1;
}

// From src/Animation/0x00813030_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x00813030
Animation::AnimationTree::~AnimationTree()
{
    if (ownedBuffer)
        operator delete(ownedBuffer);
    delete[] clips;
}

// The load loop stores each node's clip handle through this helper (the exe
// takes the destination address first).
static __forceinline void AssignAnimation(Multithreading::SynchSafePointer<Animation::ModelAnimation> *handle,
                                          const Multithreading::SynchSafePointer<Animation::ModelAnimation> &animation)
{
    *handle = animation;
}

// StructReader::GetQword_0x0 (0x00880550) returns the reader's first two words
// through a hidden result slot.
struct QwordResult
{
    unsigned int w[2];
    QwordResult()
    {
    }
};

// From src/Animation/0x00813140_Animation_AnimationTree_Load.cpp
// FUNCTION: 0x00813140
void Animation::AnimationTree::Load(void *gff)
{
    {
        const wchar_t *scratch;
        Gff4::ListReader list;
        Gff4::TemplateView tv;
        Gff4::StructReader *reader = (Gff4::StructReader *)gff;

        int blk = *reader->GetQword_0x0(QwordResult().w);
        int offset = *(int *)(blk + 0x18);
        _ReadWriteBarrier();
        blk += offset;
        nameBase = blk;

        scratch = 0;
        void *f = ((Gff4::TemplateView *)reader->GetTemplateView(&tv))->FindFieldById(0xfb6);
        treeName = static_cast<const wchar_t *>(reader->ReadStringPtr(f, &scratch));
        _ReadWriteBarrier();

        void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&tv))->FindFieldById(0xfb5);
        reader->ReadList(&list, field);
        nodes = (Node *)((char *)list.first + 4);
        unsigned int count = list.first != 0 ? *(unsigned int *)list.first : 0;
        nodeCount = count;
    }

    clips = new Multithreading::SynchSafePointer<ModelAnimation>[nodeCount];

    AnimationManager *mgr = AnimationManager::Get();
    unsigned int i = 0;
    if (i < nodeCount)
    {
        do
        {
            nodeIndex[(const wchar_t *)GetNodeName(i)] = i;
            const wchar_t *clip = (const wchar_t *)GetNodeClipName(i);
            if (clip != 0)
            {
                AssignAnimation(clips + i, mgr->GetAnimation(clip));
            }
            i = i + 1;
        } while (i < nodeCount);
    }
}

// From src/Animation/0x00813300_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x00813300
Animation::AnimationTree::AnimationTree(void *gff, const Resources &resources)
{
    source = resources;
    Load(gff);
    ownedBuffer = 0;
}

// From src/Animation/0x008133E0_Animation_AnimationTree_AnimationTree.cpp
// FUNCTION: 0x008133E0
Animation::AnimationTree::AnimationTree(void *gff, void *buffer)
{
    ownedBuffer = buffer;
    Load(gff);
}

// From src/Animation/0x00813510_Animation_AnimationTree_CreateInstance.cpp
// FUNCTION: 0x00813510
void *Animation::AnimationTree::CreateInstance()
{
    Animation::ModelAnimationTree *tree = new Animation::ModelAnimationTree();
    ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> *entries =
        reinterpret_cast<ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> *>(&tree->entries);
    ((Animation::ModelAnimationTree *)entries)->ResizeEntries(nodeCount);
    for (unsigned int i = 0; i < nodeCount; i++)
    {
        Animation::ModelAnimationTree::Entry &e = (*entries)[i];
        reinterpret_cast<Multithreading::SynchSafePointer<ModelAnimation> &>(e) = clips[i];
        bool active = nodes[i].count > 0;
        e.alive = active;
        if (active)
        {
            e.tween.SetImmediate(1.0f);
        }
    }
    tree->treeDefinition = this;
    return tree;
}

// The node-index lookup (0x005ABAF0, the same code as
// GraphicsStructures::DependencyList::FindDependency, which owns the address).
Animation::AnimationTree::NodeIndex::Cursor Animation::AnimationTree::NodeIndex::FindCursor(const wchar_t *const &key)
{
    Cursor result;
    Iterator entry = lower_bound(key);
    if (entry != end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}
