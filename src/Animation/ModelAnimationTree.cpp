// The original translation unit of the object 0x00813710..0x008150F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/ModelAnimationTree.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/Object.h"
#include "VC8VectorAccess.h"
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

using namespace Animation;

template __declspec(noinline) void std::vector<Animation::BlendTreeNode>::push_back(const Animation::BlendTreeNode &);
template __declspec(noinline) std::vector<Animation::ModelAnimationTree::Entry>::~vector();

// Externally defined STL/ECBase specializations (reduces redundant COMDATs).
template <> void ECBase::ECDynArray<ECBase::ECString>::InsertAt(const ECBase::ECString &, unsigned int);
template <> void ECBase::ECDynArray<unsigned int>::ReserveIfAboveSize(unsigned int);

static __forceinline unsigned int EntryInlineSize(ModelAnimationTree *t)
{
    return VC8VectorFirst(t->entries) == 0 ? 0 : (unsigned int)(VC8VectorLast(t->entries) - VC8VectorFirst(t->entries));
}

static __forceinline ModelAnimationTree::Entry *EntryRawAt(ModelAnimationTree *t, unsigned int n)
{
    if (!(n < EntryInlineSize(t)))
        _invalid_parameter_noinfo();
    return VC8VectorFirst(t->entries) + n;
}

static __forceinline ModelAnimationTree::Entry *EntryCheckedAt(ModelAnimationTree *t, unsigned int n)
{
    if (n < EntryInlineSize(t))
        return EntryRawAt(t, n);
    return (ModelAnimationTree::Entry *)&ECBase::ECDynArray<ModelAnimationTree::Entry>::s_default;
}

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
    return reinterpret_cast<ModelAnimation *>(p);
}

static __forceinline GraphicsStructures::Object *ModelObject(int model)
{
    return reinterpret_cast<GraphicsStructures::Object *>(model);
}

template <>
Animation::ClipContribution ECBase::ECDynArray<Animation::ClipContribution>::s_default = Animation::ClipContribution();

// Non-ModelAnimationTree COMDAT stray (GOG copy lives in src/Rendering/Object.cpp):
// FUNCTION: 0x00544C60 ECBase::ECDynArray<Animation::BlendNode>::At

// FUNCTION: 0x00813630
float ModelAnimationTree::GetWeightByName(const void *name)
{
    int index = FindNode(name);
    return GetWeight(index);
}

// FUNCTION: 0x00813650
bool ModelAnimationTree::HasNode(const void *nameKey)
{
    return FindNode(nameKey) != -1;
}

// FUNCTION: 0x00813670
void ModelAnimationTree::Entry::SetTime(float *seconds)
{
    double t = (double)*seconds * 65535.0;
    double r = t / (double)GetClipLength();
    playhead = (unsigned short)(int)r;
}

// FUNCTION: 0x008136C0
void ModelAnimationTree::Entry::SetPreviousTime(float *seconds)
{
    double t = (double)*seconds * 65535.0;
    double r = t / (double)GetClipLength();
    previousTime = (unsigned short)(int)r;
}

// FUNCTION: 0x00813710
int ModelAnimationTree::GetTreeName()
{
    return reinterpret_cast<int>(treeDefinition.Get()->treeName);
}

// FUNCTION: 0x00813720
int ModelAnimationTree::FindNode(const void *nameKey)
{
    return treeDefinition.Get()->FindEntryIndex(static_cast<const wchar_t *>(nameKey));
}

// FUNCTION: 0x00813740
bool ModelAnimationTree::SetWeight(void *node, float target, float blend)
{
    int idx = FindNode(node);
    WeightTween *tw = 0;
    if (idx != -1)
    {
        Entry *e = (unsigned int)idx < entries.size() ? VC8VectorFirst(entries) + idx
                                                      : (Entry *)&ECBase::ECDynArray<Entry>::s_default;
        if (e)
            tw = &e->tween;
    }
    if (!tw)
        return false;
    if (blend == -1.0f)
        tw->SetImmediate(target);
    else
        tw->SetLinear(target, blend);
    return true;
}

// FUNCTION: 0x008137E0
bool ModelAnimationTree::SetWeightEased(void *name, float target, float blend)
{
    int idx = FindNode(name);
    WeightTween *tw = 0;
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned)idx < entries.size())
            e = VC8VectorFirst(entries) + idx;
        else
            e = (Entry *)&ECBase::ECDynArray<Entry>::s_default;
        if (e)
            tw = &e->tween;
    }
    if (!tw)
        return false;
    tw->SetEased(target, blend);
    return true;
}

// FUNCTION: 0x00813860
bool ModelAnimationTree::SetWeightCurve(void *node, void *curve, bool fadeIn)
{
    int idx = FindNode(node);
    Entry *e = idx == -1 ? 0
                         : ((unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx
                                                           : (Entry *)&ECBase::ECDynArray<Entry>::s_default);
    WeightTween *tw = e ? &e->tween : 0;
    if (!tw)
        return false;
    tw->SetCurve(curve, fadeIn);
    return true;
}

// FUNCTION: 0x008138D0
bool ModelAnimationTree::SetNotifyTime(void *name, float seconds)
{
    bool ok = false;
    int index = FindNode(name);
    if (index != -1)
    {
        Entry *entry = EntryCheckedAt(this, (unsigned int)index);
        if (entry)
        {
            entry->notifyTime = seconds;
            ok = true;
        }
    }
    return ok;
}

// FUNCTION: 0x00813950
float ModelAnimationTree::GetWeight(int index)
{
    Entry *e = 0;
    if (index != -1)
    {
        e = EntryCheckedAt(this, (unsigned int)index);
    }
    WeightTween *t = 0;
    if (e != 0)
    {
        t = &e->tween;
    }
    if (t == 0)
    {
        return -1.0f;
    }
    return t->currentWeight;
}

// FUNCTION: 0x008139B0
unsigned char ModelAnimationTree::IsActive(int index)
{
    Entry *e = 0;
    if (index != -1)
    {
        e = EntryCheckedAt(this, (unsigned int)index);
    }
    return e->alive;
}

// FUNCTION: 0x00813A00
bool ModelAnimationTree::StopNode(void *name)
{
    int idx = FindNode(name);
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned int)idx < entries.size())
        {
            e = VC8VectorFirst(entries) + idx;
        }
        else
        {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0)
        {
            e->alive = false;
            if (e->clipId != 0xffff)
            {
                ModelObject(model)->ReleaseTrackRow(e->clipId);
                e->clipId = 0xffff;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00813A80
bool ModelAnimationTree::SetSpeed(void *name, float speed)
{
    int idx = FindNode(name);
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned)idx < entries.size())
        {
            e = VC8VectorFirst(entries) + idx;
        }
        else
        {
            e = (Entry *)&ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0)
        {
            double t = speed * 65535.0;
            e->rate = (float)(t / e->GetClipLength());
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00813B00
bool ModelAnimationTree::Seek(void *name, float seconds, bool fireEvents)
{
    int idx = FindNode(name);
    AnimationTree::Node *records = treeDefinition.Get()->nodes;
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned int)idx < entries.size())
        {
            e = VC8VectorFirst(entries) + idx;
        }
        else
        {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0)
        {
            ModelObject(model)->ResetClipKeyCursors(e);
            e->previousTime = e->playhead;
            e->SetTime(&seconds);
            if (fireEvents && e->alive && e->tween.currentWeight > 0.0f)
            {
                e->FireEvents((void *)ModelObject(model)->slot15(), treeDefinition.Get()->GetNodeName(idx),
                              (unsigned int)records[idx].playbackFlags, 0.10000000149011612);
                e->SetPreviousTime(&seconds);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00813C10
float ModelAnimationTree::GetTime(void *name)
{
    float result = 0.0f;
    int idx = FindNode(name);
    if (idx != -1)
    {
        do
        {
            Entry *e = (unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx
                                                      : (Entry *)&ECBase::ECDynArray<Entry>::s_default;
            if (!e)
                break;
            float t = (float)e->GetPlayhead();
            float len = e->GetClipLength();
            result = (t / 65535.0) * len;
        } while (0);
    }
    return result;
}

// FUNCTION: 0x00813CA0
bool ModelAnimationTree::IsLooping(void *name, bool *looping)
{
    bool found = false;
    int node = FindNode(name);
    if (node != -1)
    {
        found = true;
        AnimationTree *tree = treeDefinition.Get();
        unsigned char v = ~static_cast<unsigned char>(tree->nodes[node].playbackFlags);
        *(unsigned char *)looping = (unsigned char)(v & (unsigned char)found);
    }
    return found;
}

// FUNCTION: 0x00813CF0
unsigned char ModelAnimationTree::GetNodesWithClips(void *outVector)
{
    return treeDefinition.Get()->GetNodesWithClips(*static_cast<ECBase::ECDynArray<unsigned int> *>(outVector));
}

// FUNCTION: 0x00813D10
bool ModelAnimationTree::GetClipNames(void *out)
{
    return treeDefinition.Get()->GetClipNames(static_cast<ECBase::ECDynArray<unsigned int> *>(out));
}

// FUNCTION: 0x00813D30
void ModelAnimationTree::GetNodeNames(void *outVector)
{
    treeDefinition.Get()->GetNodeNames(static_cast<ECBase::ECDynArray<const wchar_t *> *>(outVector));
}

// FUNCTION: 0x00813D50
bool ModelAnimationTree::BindClip(void *clipHandle, void *nodes, void *out)
{
    AsModelAnimation(static_cast<Entry *>(clipHandle)->Get())
        ->BindTracks(*static_cast<const ECBase::ECDynArray<GraphicsStructures::ExportValue> *>(nodes),
                     static_cast<TrackCursor *>(out));
    return true;
}

// FUNCTION: 0x00813D70
bool ModelAnimationTree::PlayNode(void *node, float speed, float startTime)
{
    int idx = FindNode(node);
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned)idx < entries.size())
        {
            e = VC8VectorFirst(entries) + idx;
        }
        else
        {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0)
        {
            double t = speed * 65535.0;
            e->alive = true;
            e->rate = (float)(t / e->GetClipLength());
            e->SetTime(&startTime);
            e->SetPreviousTime(&startTime);
            if (e->target != 0)
            {
                e->eventIndex = reinterpret_cast<ModelAnimation *>(e->Get())->FindEventIndex(startTime);
            }
            else
            {
                e->eventIndex = -1;
            }
            e->notifyTime = -1.0f;
            ModelObject(model)->ResetClipKeyCursors(e);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00813E60
float ModelAnimationTree::GetClipLength(void *node)
{
    float result = -1.0f;
    int idx = FindNode(node);
    if (idx != -1)
    {
        Entry *e;
        if ((unsigned)idx < entries.size())
        {
            e = VC8VectorFirst(entries) + idx;
        }
        else
        {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        if (e != 0)
        {
            result = e->GetClipLength();
        }
    }
    return result;
}

static __forceinline unsigned char ReadClipAdditive(ModelAnimationTree::Entry *entry)
{
    if (entry->target)
    {
        ModelAnimation *animation = AsModelAnimation(entry->Get());
        animation->Load();
        return animation->isAdditive;
    }
    return 0;
}

// FUNCTION: 0x00813EE0
bool ModelAnimationTree::IsAdditive(void *node, unsigned char *out)
{
    bool result = false;
    int index = FindNode(node);
    Entry *entry = 0;
    if (index != -1)
        entry = EntryCheckedAt(this, (unsigned int)index);
    if (entry)
    {
        result = true;
        *out = ReadClipAdditive(entry);
    }
    return result;
}

static __forceinline unsigned char ReadClipOverride(ModelAnimationTree::Entry *entry)
{
    if (entry->target)
    {
        ModelAnimation *animation = AsModelAnimation(entry->Get());
        animation->Load();
        return animation->isOverride;
    }
    return 0;
}

// FUNCTION: 0x00813F70
bool ModelAnimationTree::IsOverride(void *node, unsigned char *out)
{
    bool result = false;
    int index = FindNode(node);
    Entry *entry = 0;
    if (index != -1)
        entry = EntryCheckedAt(this, (unsigned int)index);
    if (entry)
    {
        result = true;
        *out = ReadClipOverride(entry);
    }
    return result;
}

// FUNCTION: 0x00814000
int ModelAnimationTree::CountClips()
{
    int count = 0;
    for (unsigned int i = 0; i < entries.size(); ++i)
    {
        if (EntryCheckedAt(this, i)->target != 0)
            ++count;
    }
    return count;
}

// FUNCTION: 0x00814080
void *ModelAnimationTree::GetEntry(void *name)
{
    int idx = FindNode(name);
    if (idx != -1)
        return (unsigned int)idx < entries.size() ? VC8VectorFirst(entries) + (unsigned int)idx
                                                  : (Entry *)&ECBase::ECDynArray<Entry>::s_default;
    return 0;
}

// FUNCTION: 0x008140E0
void ModelAnimationTree::ClearClipIds()
{
    unsigned count = EntryInlineSize(this);
    for (unsigned i = 0; i < count; ++i)
    {
        EntryCheckedAt(this, i)->clipId = 0xffff;
    }
}

// FUNCTION: 0x00814160
void ModelAnimationTree::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    Entry *begin = VC8VectorFirst(entries);
    unsigned int count;
    if (begin == 0)
    {
        count = (unsigned int)begin;
    }
    else
    {
        count = VC8VectorLast(entries) - begin;
    }
    *bytes = *bytes + count * 0x34 + 0x60;
}

// FUNCTION: 0x008141B0
void ModelAnimationTree::EntryRange(void **begin, void **end)
{
    std::vector<Entry> *vec = reinterpret_cast<std::vector<Entry> *>(this);
    if (!vec->empty())
    {
        *begin = &*vec->begin();
        *end = &*(vec->end() - 1) + 1;
        return;
    }
    *begin = 0;
    *end = 0;
}

// FUNCTION: 0x00814260
void ModelAnimationTree::Advance(double dt, bool fireEvents)
{
    int base = (int)treeDefinition.Get()->nodes;
    AnimationTree *tree = treeDefinition.Get();
    GraphicsStructures::Object *obj = ModelObject(model);
    void *sink = (void *)obj->slot15();
    Entry *p;
    Entry *end;
    reinterpret_cast<ModelAnimationTree *>(&entries)->EntryRange((void **)&p, (void **)&end);
    unsigned int index = 0;
    Entry *e = p;
    if (e < end)
    {
        p = (Entry *)(base + 8);
        do
        {
            unsigned int flags = *(unsigned int *)p;
            e->RetireIfFinished(obj, flags);
            e->previousTime = e->playhead;
            if (e->alive)
            {
                e->Advance(dt, flags);
                if (fireEvents == 1)
                {
                    e->FireEvents(sink, tree->GetNodeName(index), flags, dt);
                }
            }
            p = (Entry *)((char *)p + 0x1c);
            e++;
            index++;
            _ReadBarrier();
        } while (e < end);
    }
}

// FUNCTION: 0x00814340
void ModelAnimationTree::UpdateWeights()
{
    GraphicsStructures::Object *obj = ModelObject(model);
    float dt = (float)(AnimationManager::Get()->GetFrameDelta((bool)((~(unsigned char)(obj->flags >> 13)) & 1)) *
                       obj->animationSpeed);

    Entry *it;
    Entry *end;
    {
        Entry *begin;
        Entry *last;
        reinterpret_cast<ModelAnimationTree *>(&entries)->EntryRange((void **)&begin, (void **)&last);
        it = begin;
        end = last;
    }

    for (; it < end; ++it)
    {
        if (it->alive)
        {
            float w = it->tween.Update(dt);
            if (it->target != 0 && w > 0.0f && it->clipId == 0xffff)
            {
                ModelObject(model)->AcquireTrackRow(this, it);
            }
        }
    }
}

namespace Animation
{
// From
// src/Animation/0x008143F0_Animation_ModelAnimationTree_EntryVector_Back.cpp
// FUNCTION: 0x008143F0
ModelAnimationTree::Entry *ModelAnimationTree::EntryVector::Back()
{
    if (!empty())
    {
        return &*(end() - 1);
    }
    return &ECBase::ECDynArray<ModelAnimationTree::Entry>::s_default;
}

} // namespace Animation

// FUNCTION: 0x00814460 ECBase::ECDynArray<Animation::ClipContribution>::Back
template Animation::ClipContribution &ECBase::ECDynArray<Animation::ClipContribution>::Back();

// FUNCTION: 0x00814530
ModelAnimationTree::~ModelAnimationTree()
{
}

// FUNCTION: 0x00814710
void ModelAnimationTree::DumpDebug(void *outLines)
{
    void *dc = outLines;
    ECBase::ECString line;
    ECBase::ECString nodes(L"     Nodes: | ");
    ECBase::ECString fmt;
    bool hasNodes = false;
    struct
    {
        float w;
        volatile int off;
    } state;
    state.off = 0;
    unsigned int i = 0;
head:
    if (i >= DumpEntriesSize(this))
    {
        goto done;
    }
    {
        Entry *e;
        if (i < DumpEntriesSize(this))
        {
            e = (Entry *)(*(int volatile *)&TreeEntries(this).RawFirstRef() + state.off);
        }
        else
        {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
        state.w = e->tween.currentWeight;
        if (e->GetClipLength() < 0.0f)
        {
            if (state.w > 0.0f)
            {
                hasNodes = true;
                const wchar_t *name = (const wchar_t *)treeDefinition.Get()->GetNodeName(i);
                nodes.append(name);
                ECBase::ECString::Format(&fmt, L" %.4f | ", (double)state.w);
                nodes.append(fmt);
                i++;
                state.off += 0x34;
                goto head;
            }
        }
        else
        {
            if (e->alive)
            {
                line.Assign(L"     ");
                if (state.w > 0.0f)
                {
                    line.append(L"..........");
                }
                if (e->GetClipLength() > -1.0f)
                {
                    const wchar_t *name = (const wchar_t *)treeDefinition.Get()->GetNodeName(i);
                    line.append(name);
                    line.append(L"");
                    unsigned short ph = e->GetPlayhead();
                    float pos = (float)ph / 65535.0;
                    ECBase::ECString::Format(&fmt, L"   \tPos: %.2f   \tWt: %.4f", (double)pos, (double)state.w);
                    line.append(fmt);
                }
                ((ECBase::ECDynArray<ECBase::ECString> *)dc)->push_back(line);
            }
        }
        i = i + 1;
        state.off = state.off + 0x34;
        goto head;
    }
done:
    if (hasNodes)
    {
        ((ECBase::ECDynArray<ECBase::ECString> *)dc)->InsertAt(nodes, 0);
    }
}

template __declspec(noinline) void std::vector<Animation::ClipContribution>::resize(unsigned);

template __declspec(noinline) void std::vector<Animation::BlendNode>::resize(unsigned);

template __declspec(noinline) void std::vector<unsigned>::resize(unsigned);

template __declspec(noinline) void std::vector<unsigned>::push_back(const unsigned &);

namespace Animation
{
static __forceinline ModelAnimationTree::Entry &CollectEntry(ModelAnimationTree::EntryVector &entries, unsigned index)
{
    typedef ModelAnimationTree::Entry Entry;
    if (index < entries.size())
        return entries[index];
    return ECBase::ECDynArray<Entry>::s_default;
}

static __forceinline void AppendContribution(ECBase::ECDynArray<ClipContribution> &layers,
                                             ModelAnimationTree::Entry &entry, const Math::Vector4f &currentScale)
{
    float weight = entry.tween.currentWeight;
    if (weight > 0)
    {
        layers.resize(layers.GetSize() + 1);
        ClipContribution &out = layers.Back();
        out.time = entry.GetPlayhead();
        out.weight = weight;
        out.track = entry.clipId;
        memcpy(out.scale, &currentScale.x, sizeof(out.scale));
    }
}

static __forceinline BlendTreeNode &CachedRoot(int (&prefix)[9])
{
    return *reinterpret_cast<BlendTreeNode *>(prefix);
}

static __forceinline ModelAnimation &LoadedClip(ModelAnimationTree::Entry &entry)
{
    ModelAnimation *clip = AsModelAnimation(entry.Get());
    clip->Load();
    return *clip;
}

// FUNCTION: 0x008149D0
void ModelAnimationTree::CollectActiveClips(ECBase::ECDynArray<BlendTreeNode> *normal,
                                            ECBase::ECDynArray<ClipContribution> *overrides,
                                            ECBase::ECDynArray<ClipContribution> *additives, Math::Vector4f *scale)
{
    unsigned count = treeDefinition.Get()->nodeCount;
    const AnimationTree::Node *nodes = treeDefinition.Get()->nodes;
    float maximumWeight = 0.0f;
    Math::Vector4f currentScale(0.0f, 0.0f, 0.0f);
    unsigned base = normal->size();
    activeNodeIndices.ReserveIfAboveSize(count);
    if (entries.Back()->tween.currentWeight > 0.0f)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            Entry &entry = CollectEntry(entries, i);
            if (!entry.alive)
                continue;
            if (entry.IsValid() && LoadedClip(entry).ignoreScale == 1)
            {
                currentScale.x = currentScale.y = currentScale.z = 1.0f;
            }
            else
            {
                currentScale.v = scale->v;
            }
            if (entry.IsValid() && LoadedClip(entry).isAdditive)
            {
                AppendContribution(*additives, entry, currentScale);
                continue;
            }
            if (entry.IsValid() && LoadedClip(entry).isOverride)
            {
                AppendContribution(*overrides, entry, currentScale);
                continue;
            }
            const AnimationTree::Node &node = nodes[i];
            float pathWeight = 0.0f;
            unsigned children = 0;
            unsigned first = 0;
            bool keepSingleChild = false;
            unsigned cursor = 0;
            if (!node.childCount && entry.clipId != 0xffff)
            {
                pathWeight = entry.tween.currentWeight;
                for (unsigned parent = node.parent; pathWeight > 0.0f && parent != ~0u; parent = nodes[parent].parent)
                    pathWeight *= CollectEntry(entries, parent).tween.currentWeight;
            }
            else
            {
                unsigned size = activeNodeIndices.size();
                for (; cursor < size; ++cursor)
                {
                    unsigned index = activeNodeIndices[cursor];
                    if (index >= node.firstChild && index < node.firstChild + node.childCount)
                    {
                        first = cursor;
                        children = 1;
                        while (++cursor < size && activeNodeIndices[cursor] < node.firstChild + node.childCount)
                            ++children;
                        break;
                    }
                }
                if (children == 1)
                {
                    // Reuse a lone child near the end of the active list.
                    if (first + 2 >= activeNodeIndices.size())
                    {
                        float childWeight = entry.tween.currentWeight;
                        static_cast<BlendTreeNode *>(normal->At(first + base))->weight = childWeight;
                        *static_cast<unsigned *>(activeNodeIndices.At(first)) = i;
                    }
                    else
                        keepSingleChild = true;
                }
            }
            if (!(pathWeight > 0.0f))
            {
                if (children <= 1 && keepSingleChild != true)
                    continue;
            }
            activeNodeIndices.push_back(i);
            normal->resize(normal->GetSize() + 1);
            BlendNode &out = normal->Back();
            out.time = entry.GetPlayhead();
            out.weight = entry.tween.currentWeight;
            out.track = entry.clipId;
            out.firstChild = first + base;
            out.childCount = children;
            memcpy(out.sample, &currentScale.x, sizeof(out.sample));
            maximumWeight = maximumWeight > pathWeight ? maximumWeight : pathWeight;
        }
        if (activeNodeIndices.size())
        {
            CachedRoot(cachedRootPrefix) = normal->Back();
            weight = maximumWeight;
            normal->resize(normal->size() - 1);
            activeNodeIndices.resize(0);
            return;
        }
        else
            weight = 0.0f;
    }
    else
        weight = 0.0f;
    activeNodeIndices.resize(0);
}

} // namespace Animation

// FUNCTION: 0x00814FA0
bool ModelAnimationTree::AppendCachedRoot(std::vector<BlendTreeNode> *normalNodes)
{
    if (weight > 0)
    {
        normalNodes->push_back(CachedRoot(cachedRootPrefix));
        return true;
    }
    return false;
}

// FUNCTION: 0x00814FD0
inline void *ModelAnimationTree::GetTreeHandle(void *out)
{
    __assume(out != 0);
    volatile int spare = 0;
    static_cast<Multithreading::SynchSafePointer<AnimationTree> *>(out)->CopyFrom(treeDefinition);
    return out;
}

namespace Animation
{
// From
// src/Animation/0x00814FF0_Animation_ModelAnimationTree_EntryVector_EntryVector.cpp
// FUNCTION: 0x00814FF0
ModelAnimationTree::EntryVector::EntryVector(unsigned int n)
{
    unsigned int count = 0;
    if (n > count)
    {
        resize(n, ModelAnimationTree::Entry(false, 1.0f));
    }
}

} // namespace Animation

// FUNCTION: 0x00815070
ModelAnimationTree::ModelAnimationTree()
    : IModelAnimationTree(), model(0), treeDefinition(0), entries(0), activeNodeIndices(0)
{
}

// FUNCTION: 0x00AD3650 `dynamic initializer for 'ECBase::ECDynArray<Animation::ClipContribution>::s_default''
