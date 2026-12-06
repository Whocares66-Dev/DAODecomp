// The original translation unit of the object 0x00811BD0..0x00813710 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/ModelAnimationTree.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/Object.h"

using namespace Animation;

#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/BlendNode.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) void std::vector<Animation::BlendTreeNode>::push_back(const Animation::BlendTreeNode &);

static __forceinline ECBase::ECDynArray<ModelAnimationTree::Entry> &TreeEntries(ModelAnimationTree *t)
{
    return static_cast<ECBase::ECDynArray<ModelAnimationTree::Entry> &>(
        static_cast<std::vector<ModelAnimationTree::Entry> &>(t->entries));
}

static __forceinline unsigned int DumpEntriesSize(ModelAnimationTree *t)
{
    int b = *(int volatile *)&TreeEntries(t).RawFirstRef();
    if (!b)
        return 0;
    return (*(int volatile *)&TreeEntries(t).RawLastRef() - b) / 0x34;
}

static __forceinline ModelAnimation *AsModelAnimation(int *p)
{
    return static_cast<ModelAnimation *>(static_cast<void *>(p));
}

#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Gff4
{
void *ReadStringPtrAt(void *base, int offset);

}

__declspec(noinline) inline void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        int *base = (int *)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int *)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void **)defaultValue;
}

__declspec(noinline) inline void *Gff4::StructReader::ReadList(void *field, void *valueRef)
{
    Gff4::ListReader *out = (Gff4::ListReader *)field;
    if (valueRef != 0)
    {
        int idx = *(int *)(dataPtr + ((Gff4::Field *)valueRef)->offset);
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

// Non-AnimationTree COMDAT stray:
// FUNCTION: 0x004572A0 ECBase::ECDynArray<unsigned int>::ReserveIfAboveSize

// FUNCTION: 0x00811BD0
unsigned short Animation::ModelAnimationTree::Entry::GetPlayhead()
{
    return playhead;
}

// FUNCTION: 0x00811BE0
void ModelAnimationTree::Entry::Advance(double dt, unsigned int flags)
{
    if (rate != 0.0f)
    {
        int step = (int)((double)rate * dt);
        int v = (int)(unsigned short)step + (int)playhead;
        unsigned char nf = (unsigned char)~flags;
        if (nf & 1)
        {
            v = (v + 0x10000) % 0x10000;
        }
        else
        {
            v &= (v <= 0) - 1;
            if (v >= 0xffff)
                v = 0xffff;
        }
        playhead = (unsigned short)v;
    }
}

// FUNCTION: 0x00811C70
void ModelAnimationTree::Entry::RetireIfFinished(void *model, unsigned int flags)
{
    if (alive)
    {
        float zero = 0.0f;
        int keep = ((flags & 1) == 0) || playhead != 0xffff || tween.currentWeight > zero;
        unsigned char keepByte = (unsigned char)keep;
        alive = keepByte;
        if (!keepByte)
        {
            tween.SetImmediate(0.0f);
            notifyTime = -1.0f;
            ((GraphicsStructures::Object *)model)->ReleaseTrackRow(clipId);
            clipId = 0xffff;
        }
    }
}

// FUNCTION: 0x00811CE0
float ModelAnimationTree::Entry::GetClipLength()
{
    float result = -1.0f;
    if (target != 0)
    {
        ModelAnimation *animation = AsModelAnimation(Get());
        animation->Load();
        result = animation->clipLength;
    }
    return result;
}

// FUNCTION: 0x00811D10
void Animation::ModelAnimationTree::Entry::FireEvents(void *sink, void *nodeName, unsigned int flags, double dt)
{
    if (!IsValid())
        return;

    int position = playhead;
    const unsigned int cycles = static_cast<unsigned int>(floor(dt / GetClipLength()));
    const int cycleTicks = cycles * 65535;
    if (rate >= 0.0f)
    {
        if (playhead < static_cast<unsigned short>(previousTime))
            position += 65535;
        position += cycleTicks;
    }
    else
    {
        if (playhead > static_cast<unsigned short>(previousTime))
            position -= 65535;
        position -= cycleTicks;
    }

    eventIndex = static_cast<ModelAnimation *>(static_cast<void *>(Get()))
                     ->SweepEvents((unsigned int)sink, static_cast<const wchar_t *>(nodeName), dt,
                                   (GetClipLength() / 65535.0f) * position, (GetClipLength() / 65535.0f) * previousTime,
                                   notifyTime, eventIndex, (flags & 1) == 0, tween.currentWeight > 0.0f);
}

// From src/Animation/0x00811E30_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x00811E30
ModelAnimationTree::Entry::~Entry()
{
}

// FUNCTION: 0x00811E90
ModelAnimationTree::Entry &ModelAnimationTree::Entry::operator=(const Entry &other)
{
    Multithreading::SynchSafePointer<int>::operator=(other);
    memcpy(&tween, &other.tween, sizeof(tween));
    rate = other.rate;
    notifyTime = other.notifyTime;
    eventIndex = other.eventIndex;
    clipId = other.clipId;
    playhead = other.playhead;
    previousTime = other.previousTime;
    alive = other.alive;
    return *this;
}

// From src/Animation/0x00811F00_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x00811F00
ModelAnimationTree::Entry::Entry(const Entry &other) : Multithreading::SynchSafePointer<int>(0)
{
    *this = other;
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

// FUNCTION: 0x00812320
int Animation::AnimationTree::FindEntryIndex(const wchar_t *name)
{
    std::pair<NodeIndex::const_iterator, bool> found = nodeIndex.FindCursor(name);
    if (found.second)
        return found.first->second;
    return -1;
}

// From src/Animation/0x00812830_Animation_AnimationTree_GetClipNames.cpp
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

// The exe calls vector<const wchar_t*>::resize(count) out of line (0x005AE960).
template __declspec(noinline) void std::vector<const wchar_t *>::resize(unsigned int);

// From src/Animation/0x008128E0_Animation_AnimationTree_GetNodeNames.cpp
// FUNCTION: 0x008128E0
bool Animation::AnimationTree::GetNodeNames(ECBase::ECDynArray<const wchar_t *> *outVector)
{
    outVector->resize(nodeCount);
    for (unsigned int index = 0; index < nodeCount; ++index)
    {
        const wchar_t **dst = &(*outVector)[index];
        const wchar_t *n = static_cast<const wchar_t *>(GetNodeName(index));
        *dst = n;
    }
    return true;
}

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00812F20_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F20 Multithreading::SynchSafePointerList<Animation::AnimationTree>::SynchSafePointerList
template <class T> Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x00812F70_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F70 Multithreading::SynchSafePointerList<Animation::AnimationTree>::~SynchSafePointerList
template <class T> Multithreading::SynchSafePointerList<T>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<T> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        Multithreading::SynchSafePointer<void> **p = &v->Back();
        ((Multithreading::SynchSafePointer<T> *)*p)->operator=(0);
        v = &self->holders;
    }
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

// FUNCTION: 0x008134B0
void ModelAnimationTree::ResizeEntries(unsigned int count)
{
    static_cast<std::vector<Entry> *>(static_cast<void *>(this))->resize(count, Entry(false, 1.0f));
}

// From src/Animation/0x00813510_Animation_AnimationTree_CreateInstance.cpp
// FUNCTION: 0x00813510
void *Animation::AnimationTree::CreateInstance()
{
    Animation::ModelAnimationTree *tree = new Animation::ModelAnimationTree();
    ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> *entries =
        static_cast<ECBase::ECDynArray<Animation::ModelAnimationTree::Entry> *>(static_cast<void *>(&tree->entries));
    ((Animation::ModelAnimationTree *)entries)->ResizeEntries(nodeCount);
    for (unsigned int i = 0; i < nodeCount; i++)
    {
        Animation::ModelAnimationTree::Entry &e = (*entries)[i];
        *static_cast<Multithreading::SynchSafePointer<ModelAnimation> *>(static_cast<void *>(&e)) = clips[i];
        bool active = nodes[i].childCount > 0;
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
