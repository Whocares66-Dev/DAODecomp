// The GOG 1.05 code range [0x00811BD0, 0x00813630) starts with ModelAnimationTree::Entry::GetPlayhead.
// AnimationTree::CreateInstance precedes ModelAnimationTree::GetWeightByName.

#include "PCH/AnimationPCH.h"
#include "Gff4/FieldIds.h"
#include "Animation/ModelAnimationTree.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/Object.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include <string.h>

using namespace Animation;

// The exe calls vector<const wchar_t*>::resize(count) out of line (0x005AE960).
extern template void std::vector<const wchar_t *>::resize(unsigned int);

__declspec(noinline) inline Gff4::ListReader *Gff4::StructReader::ReadList(Gff4::ListReader *out, Gff4::Field *field)
{
    if (field)
    {
        unsigned int offset;
        memcpy(&offset, dataPtr + field->offset, sizeof(offset));
        if (offset != ~0u)
        {
            const unsigned int type = static_cast<unsigned short>(field->typeWord);
            Gff4::FileHeader *const header = image;
            const unsigned int size = imageSize;
            out->base = header->Data() + offset;
            out->elementType = type;
            out->image = header;
            out->imageSize = size;
            return out;
        }
    }
    out->base = 0;
    out->image = 0;
    out->imageSize = 0;
    out->elementType = ~0u;
    return out;
}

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
        int step = static_cast<int>(rate * dt);
        int position = static_cast<unsigned short>(step) + playhead;
        const unsigned char loopFlags = static_cast<unsigned char>(~flags);
        if (loopFlags & 1)
            position = (position + 0x10000) % 0x10000;
        else
        {
            position = position > 0 ? position : 0;
            if (position >= 0xffff)
                position = 0xffff;
        }
        playhead = static_cast<unsigned short>(position);
    }
}

// FUNCTION: 0x00811C70
void ModelAnimationTree::Entry::RetireIfFinished(GraphicsStructures::Object *model, unsigned int flags)
{
    if (alive)
    {
        alive = (flags & 1) == 0 || playhead != 0xffff || tween.currentWeight > 0.0f;
        if (!alive)
        {
            tween.SetImmediate(0.0f);
            notifyTime = -1.0f;
            model->ReleaseTrackRow(clipId);
            clipId = 0xffff;
        }
    }
}

// FUNCTION: 0x00811CE0
float ModelAnimationTree::Entry::GetClipLength()
{
    float result = -1.0f;
    if (IsValid())
    {
        ModelAnimation *animation = Get();
        animation->Load();
        result = animation->clipLength;
    }
    return result;
}

// FUNCTION: 0x00811D10
void Animation::ModelAnimationTree::Entry::FireEvents(unsigned int owner, const wchar_t *nodeName, unsigned int flags,
                                                      double dt)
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

    eventIndex = Get()->SweepEvents(owner, nodeName, dt, (GetClipLength() / 65535.0f) * position,
                                    (GetClipLength() / 65535.0f) * previousTime, notifyTime, eventIndex,
                                    (flags & 1) == 0, tween.currentWeight > 0.0f);
}

// FUNCTION: 0x00811E30
ModelAnimationTree::Entry::~Entry()
{
}

// FUNCTION: 0x00811E90
ModelAnimationTree::Entry &ModelAnimationTree::Entry::operator=(const Entry &other)
{
    Multithreading::SynchSafePointer<ModelAnimation>::operator=(other);
    tween = other.tween;
    rate = other.rate;
    notifyTime = other.notifyTime;
    eventIndex = other.eventIndex;
    clipId = other.clipId;
    playhead = other.playhead;
    previousTime = other.previousTime;
    alive = other.alive;
    return *this;
}

// FUNCTION: 0x00811F00
ModelAnimationTree::Entry::Entry(const Entry &other) : Multithreading::SynchSafePointer<ModelAnimation>(0)
{
    *this = other;
}

// FUNCTION: 0x00811F70
const wchar_t *Animation::AnimationTree::GetNodeName(unsigned int index)
{
    const int offset = nodes[index].nameOffset;
    if (offset == -1)
    {
        return 0;
    }
    return Gff4::StructReader::ListPointer::EntriesAt<wchar_t>(nameBase, offset);
}

// FUNCTION: 0x00811FA0
const wchar_t *Animation::AnimationTree::GetNodeClipName(unsigned int index)
{
    const int offset = nodes[index].clipOffset;
    if (offset == -1)
    {
        return 0;
    }
    return Gff4::StructReader::ListPointer::EntriesAt<wchar_t>(nameBase, offset);
}

// FUNCTION: 0x00811FD0 std::_Allocate<Animation::ModelAnimationTree::Entry>

// FUNCTION: 0x00812030
void Animation::AnimationTree::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes += sizeof(*this);
    *bytes += nodeCount * sizeof(*clips);
    if (source.resource != 0)
    {
        *bytes += source.Size();
    }
}

// FUNCTION: 0x00812070 std::_Copy_opt<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *>
// FUNCTION: 0x008120C0 std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *>
// FUNCTION: 0x00812110 std::fill<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry>
// FUNCTION: 0x00812140 std::_Uninit_copy<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *>
// FUNCTION: 0x008121E0 stdext::_Unchecked_move_backward<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *>
// FUNCTION: 0x00812210 std::_Uninit_fill_n<Animation::ModelAnimationTree::Entry *,unsigned int,Animation::ModelAnimationTree::Entry>
// FUNCTION: 0x008122B0 std::vector<Animation::ModelAnimationTree::Entry>::_Destroy
// FUNCTION: 0x008122E0 std::vector<Animation::ModelAnimationTree::Entry>::_Ufill

// FUNCTION: 0x00812320
int Animation::AnimationTree::FindEntryIndex(const wchar_t *name)
{
    std::pair<NodeIndex::const_iterator, bool> found = nodeIndex.FindCursor(name);
    if (found.second)
        return found.first->second;
    return -1;
}

// FUNCTION: 0x00812370 std::vector<Animation::ModelAnimationTree::Entry>::erase
// FUNCTION: 0x008123F0 std::vector<Animation::ModelAnimationTree::Entry>::_Umove
// FUNCTION: 0x00812420 std::vector<Animation::ModelAnimationTree::Entry>::_Insert_n
// FUNCTION: 0x00812710 std::vector<Animation::ModelAnimationTree::Entry>::resize

// FUNCTION: 0x00812830
bool Animation::AnimationTree::GetClipNames(ECBase::ECDynArray<const wchar_t *> *outVector)
{
    outVector->ReserveIfAboveSize(nodeCount);
    for (unsigned int index = 0; index < nodeCount; ++index)
    {
        const wchar_t *name = GetNodeClipName(index);
        if (name != 0)
        {
            outVector->push_back(name);
        }
    }
    return true;
}

// FUNCTION: 0x00812880
unsigned char Animation::AnimationTree::GetNodesWithClips(ECBase::ECDynArray<const wchar_t *> &outVector)
{
    if (nodeCount > 0)
        outVector.ReserveIfAboveSize(nodeCount);
    for (unsigned int i = 0; i < nodeCount; ++i)
    {
        if (GetNodeClipName(i))
        {
            const wchar_t *name = GetNodeName(i);
            outVector.push_back(name);
        }
    }
    return 1;
}

// FUNCTION: 0x008128E0
bool Animation::AnimationTree::GetNodeNames(ECBase::ECDynArray<const wchar_t *> *outVector)
{
    outVector->resize(nodeCount);
    for (unsigned int index = 0; index < nodeCount; ++index)
    {
        (*outVector)[index] = GetNodeName(index);
    }
    return true;
}

// FUNCTION: 0x00812940 stdext::_Hash<stdext::_Hmap_traits<wchar_t const *,unsigned int> >::insert
// FUNCTION: 0x00812E80 Multithreading::SynchSafePointer<Animation::ModelAnimation>::`default constructor closure'
// FUNCTION: 0x00812E90 stdext::hash_map<wchar_t const *,unsigned int>::operator[]

// FUNCTION: 0x00812F20 Multithreading::SynchSafePointerList<Animation::AnimationTree>::SynchSafePointerList
// FUNCTION: 0x00812F70 Multithreading::SynchSafePointerList<Animation::AnimationTree>::~SynchSafePointerList

// FUNCTION: 0x00813030
Animation::AnimationTree::~AnimationTree()
{
    if (ownedBuffer)
        operator delete(ownedBuffer);
    delete[] clips;
}

// The load loop stores each node's clip handle through this helper (the exe
// takes the destination address first).
static inline void AssignAnimation(Multithreading::SynchSafePointer<Animation::ModelAnimation> *handle,
                                   const Multithreading::SynchSafePointer<Animation::ModelAnimation> &animation)
{
    *handle = animation;
}

// FUNCTION: 0x00813110 Multithreading::SynchSafePointerList<Animation::AnimationTree>::`scalar deleting destructor'

// FUNCTION: 0x00813140
void Animation::AnimationTree::Load(Gff4::StructReader *gff)
{
    {
        Gff4::ImageView image;
        Gff4::FileHeader *const header = gff->GetQword_0x0(&image)->data;
        const unsigned int offset = header->dataOffset;
        const char *const strings = (const char *)header + offset;
        nameBase = strings;
    }

    const wchar_t *defaultName = 0;
    treeName = gff->ReadStringPtr(FindField(*gff, Gff4::FieldId::AnimationTreeName), &defaultName);

    Gff4::ListReader list;
    gff->ReadList(&list, FindField(*gff, Gff4::FieldId::AnimationTree));
    const char *data = static_cast<const char *>(list.base);
    nodes = Gff4::StructReader::ListPointer::EntriesAt<Node>(data, 0);
    nodeCount = Gff4::ListCount(list);

    clips = new Multithreading::SynchSafePointer<ModelAnimation>[nodeCount];

    AnimationManager *manager = AnimationManager::Get();
    for (unsigned int i = 0; i < nodeCount; ++i)
    {
        nodeIndex[GetNodeName(i)] = i;
        const wchar_t *clip = GetNodeClipName(i);
        if (clip)
            AssignAnimation(clips + i, manager->GetAnimation(clip));
    }
}

// FUNCTION: 0x00813300
Animation::AnimationTree::AnimationTree(Gff4::StructReader *gff, const Resources &resources)
{
    source = resources;
    Load(gff);
    ownedBuffer = 0;
}

// FUNCTION: 0x008133E0
Animation::AnimationTree::AnimationTree(Gff4::StructReader *gff, void *buffer)
{
    ownedBuffer = buffer;
    Load(gff);
}

// FUNCTION: 0x008134B0 ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>::Resize

// FUNCTION: 0x008134E0 Animation::AnimationTree::`scalar deleting destructor'

// FUNCTION: 0x00813510
Animation::ModelAnimationTree *Animation::AnimationTree::CreateInstance()
{
    ModelAnimationTree *tree = new ModelAnimationTree();
    tree->entries.Resize(nodeCount);
    for (unsigned int i = 0; i < nodeCount; ++i)
    {
        ModelAnimationTree::Entry &entry = tree->entries[i];
        Multithreading::SynchSafePointer<ModelAnimation> &handle = entry;
        handle = clips[i];
        entry.alive = nodes[i].childCount > 0;
        if (entry.alive)
        {
            entry.tween.SetImmediate(1.0f);
        }
    }
    tree->treeDefinition = this;
    return tree;
}
