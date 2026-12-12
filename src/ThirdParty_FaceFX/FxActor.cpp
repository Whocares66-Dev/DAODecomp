#include <new>
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "dao_vc8_intrin.h"
#include <string.h>

namespace OC3Ent
{
namespace Face
{

template <> FxArray<FxAnimGroup>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxAnimGroup *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

// The index of the named anim group: 0 the default group, 1..numGroups the
// array, then the mounted list.
__forceinline unsigned int FxActor::FindAnimGroupIndex(const FxName &name, unsigned int numGroups)
{
    FxAnimGroupNode *it = animGroupList.GetHead()->next;
    FxAnimGroupNode *end = animGroupList.GetHead();
    unsigned int i = 0;
    for (; it != end; it = it->next, ++i)
        if (it->group.name == name)
            return numGroups + i + 1;
    for (i = 0; i < numGroups; ++i)
        if (animGroups[i].name == name)
            return i + 1;
    if (defaultGroup.name == name)
        return 0;
    return ~0u;
}

FxClass *g_fxActorClass;
extern FxClass *g_fxNamedObjectClass;

// FUNCTION: 0x00A0A0C0
void ConstructAtFxAnimGroup(FxAnimGroup *object)
{
    new (object) FxAnimGroup;
}

// FUNCTION: 0x00A0A110
void __fastcall DestroyFxAnimGroup(FxAnimGroup *group)
{
    group->FxAnimGroup::~FxAnimGroup();
}

// FUNCTION: 0x00A0A120
template <> void FxArray<FxAnimGroup>::Remove(unsigned int index)
{
    FxAnimGroup *current = data + index;
    while (current != data + count - 1)
    {
        *current = current[1];
        ++current;
    }
    --count;
    FxAnimGroup *last = data + count;
    if (last)
        last->~FxAnimGroup();
    memset(data + count, 0, sizeof(*last));
}

// FUNCTION: 0x00A0A1A0
void FxAnimGroupNode::CopyConstruct(FxAnimGroupNode *dest, const FxAnimGroupNode &source)
{
    new (&dest->group) FxAnimGroup(source.group);
    if (dest)
    {
        dest->next = source.next;
        dest->prev = source.prev;
    }
}

// FUNCTION: 0x00A0A210
void FUN_00A0A210()
{
    if (!FxActor::actorList)
    {
        FxList<FxActor *> *list = static_cast<FxList<FxActor *> *>(FxAlloc(sizeof(*list)));
        FxActor::actorList = list;
        if (list)
            new (list) FxList<FxActor *>;
    }
}

// FUNCTION: 0x00A0A240
template <> void FxArray<FxAnimGroup>::Clear()
{
    FxAnimGroup *end = data + count;
    for (FxAnimGroup *element = data; element != end; ++element)
        if (element)
            element->~FxAnimGroup();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0A2A0 OC3Ent::Face::FxList<OC3Ent::Face::FxActor *>::Find
template FxList<FxActor *>::Iterator FxList<FxActor *>::Find(FxActor *const &);

// FUNCTION: 0x00A0A320 OC3Ent::Face::FxList<OC3Ent::Face::FxActor *>::PushBack
template <class T> void FxList<T>::PushBack(const T &value)
{
    FxListNode<T> *sentinel = End().node;
    FxListNode<T> *node = static_cast<FxListNode<T> *>(FxAlloc(sizeof(*node)));
    FxListNode<T> entry = {value, sentinel, sentinel->prev};
    if (node)
        new (node) FxListNode<T>(entry);
    node->prev->next = node;
    node->next->prev = node;
    ++count;
}

// FUNCTION: 0x00A0A5A0 OC3Ent::Face::FxList<OC3Ent::Face::FxActor *>::RemoveAll
template void FxList<FxActor *>::RemoveAll();

// FUNCTION: 0x00A0A870 OC3Ent::Face::FxList<OC3Ent::Face::FxActor *>::~FxList
template FxList<FxActor *>::~FxList();

template <class T, class Node> static inline void RemoveNode(FxList<T> &list, Node *node)
{
    if (node != list.head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->~Node();
        FxFree(node, sizeof(*node));
        --list.count;
    }
}

// FUNCTION: 0x00A0A8A0 OC3Ent::Face::FxList<OC3Ent::Face::FxActor *>::Remove
template <class T> inline void FxList<T>::Remove(Iterator pos)
{
    RemoveNode(*this, pos.node);
}

inline void FxAnimGroupList::Remove(Iterator pos)
{
    RemoveNode(*this, pos.node);
}

// FUNCTION: 0x00A0A390
template <> FxArchive &FxArray<FxAnimGroup>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned short version = 0;
        arc << version;
    }
    unsigned int length = Length();
    arc << length;
    if (arc.IsSaving())
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    else
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnimGroup *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnimGroup(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        pending.count = length;
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
    return arc;
}

// FUNCTION: 0x00A0A5F0 OC3Ent::Face::FxArray<OC3Ent::Face::FxAnimGroup>::~FxArray

// FUNCTION: 0x00A0A600
void FxActor::CompileFaceGraph()
{
    compiled.Compile(&graph);
    bones.LinkToFaceGraph(&graph, &compiled);
    FxActorInstanceList::Iterator node = instances.Begin();
    FxActorInstanceList::Iterator end = instances.End();
    while (node != end)
    {
        (*node)->SetActor(this);
        ++node;
    }
}

// FUNCTION: 0x00A0A6B0
FxActor *FxActor::FindActor(const FxName &name)
{
    if (actorList)
    {
        FxList<FxActor *>::Iterator it = actorList->Begin();
        FxList<FxActor *>::Iterator end = actorList->End();
        for (; it != end; ++it)
        {
            if ((*it)->name == name)
                return *it;
        }
    }
    return 0;
}

// FUNCTION: 0x00A0A760
bool FxActor::AddActor(FxActor *actor)
{
    if (actorList && actor && !FindActor(actor->name))
    {
        actorList->PushBack(actor);
        return true;
    }
    return false;
}

static inline void DestroyActors(FxList<FxActor *> *actors)
{
    if (actors)
        actors->~FxList();
    FxFree(FxActor::actorList, sizeof(*actors));
    FxActor::actorList = 0;
}

void FUN_00A0A7A0();

// FUNCTION: 0x00A0B4D0
void FUN_00A0B4D0()
{
    FUN_00A0A7A0();
    DestroyActors(FxActor::actorList);
}

// FUNCTION: 0x00A0A7A0
void FUN_00A0A7A0()
{
    if (FxActor::actorList)
    {
        if (FxActor::deleteRemovedActors)
        {
            FxList<FxActor *>::Iterator it = FxActor::actorList->Begin();
            FxList<FxActor *>::Iterator end = FxActor::actorList->End();
            for (; it != end; ++it)
            {
                FxActor *actor = *it;
                unsigned int size = actor->vf00()->GetSize();
                actor->~FxActor();
                FxFree(actor, size);
            }
        }
        FxActor::actorList->RemoveAll();
    }
}

// FUNCTION: 0x00A0A8D0
void FxAnimGroupList::Clear()
{
    if (head)
    {
        FxAnimGroupNode *node = head->next;
        while (node != head)
        {
            FxAnimGroupNode *old = node;
            node = node->next;
            old->~FxAnimGroupNode();
            FxFree(old, sizeof(*old));
        }
        if (head)
            head->~FxAnimGroupNode();
        FxFree(head, sizeof(*head));
        head = 0;
        count = 0;
    }
}

// FUNCTION: 0x00A0A930
bool FxActor::MountAnimSet(const FxAnimSet &animSet, int *result)
{
    const FxAnimGroup &group = animSet.GetAnimGroup();
    unsigned int numGroups = animGroups.Length();
    unsigned int index = FindAnimGroupIndex(group.name, numGroups);
    if (index == ~0u)
    {
        animGroupList.Insert(group, FxAnimGroupList::Iterator(animGroupList.GetHead()));
        if (result)
            *result = 3;
        return true;
    }
    if (result)
        *result = 0;
    return false;
}

// FUNCTION: 0x00A0A4F0
FxAnimGroupList::Iterator FxAnimGroupList::Insert(const FxAnimGroup &group, Iterator position)
{
    FxAnimGroupNode *node = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(*node)));
    FxAnimGroupNode *previous = position.node->prev;
    {
        FxAnimGroupNode copy(group, position.node, previous);
        FxAnimGroupNode::CopyConstruct(node, copy);
    }
    node->prev->next = node;
    node->next->prev = node;
    ++count;
    return Iterator(node);
}

// FUNCTION: 0x00A0AAF0
bool FxActor::RemoveActor(FxActor *actor)
{
    if (actorList && actor)
    {
        FxList<FxActor *>::Iterator it = actorList->Find(actor);
        if (it != actorList->End())
        {
            if (deleteRemovedActors)
            {
                FxActor *p = *it;
                FxClass *type = p->vf00();
                unsigned int size = type->GetSize();
                p->~FxActor();
                FxFree(p, size);
            }
            actorList->Remove(it);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A0ABB0
void FxActor::AddInstance(FxActorInstance *instance)
{
    FxActorInstanceList::Iterator it = instances.Begin();
    FxActorInstanceList::Iterator end = instances.End();
    for (; it != end; ++it)
        if (*it == instance)
            return;
    instances.PushBack(instance);
}

// FUNCTION: 0x00A0AC30
void FxActor::RemoveInstance(FxActorInstance *instance)
{
    FxActorInstanceList::Iterator it = instances.Begin();
    FxActorInstanceList::Iterator end = instances.End();
    for (; it != end; ++it)
    {
        if (*it == instance)
        {
            instances.Remove(it);
            return;
        }
    }
}

// FUNCTION: 0x00A0AD00
void FxActor::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.SerializeClassVersion("FxActor", 0, 0);
    arc << bones;
    if (version < 3)
    {
        if (arc.IsLoading())
        {
            graph.Serialize(arc);
            CompileFaceGraph();
            graph.Clear();
        }
    }
    else
    {
        arc << compiled;
    }

    if (version >= 2)
    {
        defaultGroup.Serialize(arc);
        animGroups.Serialize(arc);
    }
    else
    {
        animGroups.Serialize(arc);
        unsigned int count = animGroups.Length();
        for (unsigned int i = 0; i < count; ++i)
        {
            const bool isDefault = animGroups[i].name == FxAnimGroup::Default;
            if (isDefault)
            {
                defaultGroup = animGroups[i];
                animGroups.Remove(i);
                break;
            }
        }
    }

    if (arc.IsLoading() && version < 3)
    {
        unsigned int count = 0;
        arc << count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxName unused;
            arc << unused;
        }
    }

    if ((arc.IsLoading() && version >= 1) || arc.IsSaving())
        phonemeMap.Serialize(arc);
}

// FUNCTION: 0x00A0AEF0
void __fastcall DestroyAnimGroupList(FxAnimGroupList *list)
{
    list->~FxAnimGroupList();
}

// FUNCTION: 0x00A0AF20
FxActor::FxActor() : unk8(0), unk9(0)
{
    SetName(defaultActorName);
    defaultGroup.SetName(FxAnimGroup::Default);
}

// FUNCTION: 0x00A0B010
FxActor::~FxActor()
{
    FxActorInstanceList::Iterator it = instances.Begin();
    FxActorInstanceList::Iterator end = instances.End();
    for (; it != end; ++it)
    {
        (*it)->SetActor(0);
    }
}

// FUNCTION: 0x00A0B1D0
bool FxActor::UnmountAnimSet(const FxName &name, bool stop, int *result)
{
    FxAnimGroupNode *it = animGroupList.GetHead()->next;
    FxAnimGroupNode *end = animGroupList.GetHead();
    for (;; it = it->next)
    {
        if (it == end)
        {
            if (result)
                *result = 1;
            return false;
        }
        if (it->group.name == name)
            break;
    }

    FxActorInstanceList::Iterator p = instances.Begin();
    FxActorInstanceList::Iterator e = instances.End();
    for (; p != e; ++p)
    {
        FxActorInstance *instance = *p;
        if (instance->playback.state != 2 && instance->playback.group == name)
        {
            if (!stop)
            {
                if (result)
                    *result = 2;
                return false;
            }
            instance->StopAnim();
        }
    }
    animGroupList.Remove(it);
    if (result)
        *result = 3;
    return true;
}

FxClass *FUN_00A0B410();

static inline FxClass *ActorClass()
{
    if (!g_fxActorClass)
        g_fxActorClass = FUN_00A0B410();
    return g_fxActorClass;
}

// FUNCTION: 0x00A0B520
FxClass *FxActor::vf00()
{
    return ActorClass();
}

// FUNCTION: 0x00A0B540
void FxActor::vf04()
{
    ActorClass()->GetCurrentVersion();
}

// FUNCTION: 0x00A0B3A0
FxObject *FUN_00A0B3A0()
{
    return new FxActor;
}

// FUNCTION: 0x00A0B410
FxClass *FUN_00A0B410()
{
    return new FxClass("FxActor", 3,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxActor), FUN_00A0B3A0);
}

// Emitted with the FxActor vftable.
// FUNCTION: 0x00A0B4A0 OC3Ent::Face::FxActor::`scalar deleting destructor'

bool FxActor::deleteRemovedActors = true;
FxList<FxActor *> *FxActor::actorList;
FxName FxActor::defaultActorName;

} // namespace Face
} // namespace OC3Ent
