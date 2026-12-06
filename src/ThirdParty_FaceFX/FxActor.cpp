#include <new>
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

template <> __forceinline FxArray<FxAnimGroup>::FxArray(unsigned int length)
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
        if (animGroups.data[i].name == name)
            return i + 1;
    if (defaultGroup.name == name)
        return 0;
    return (unsigned int)-1;
}

// The name's string, an unset name taking NullName's, compared with another
// name's (inlined by FxActor::Serialize 0x00A0AD00 through the group).
static __forceinline FxRefString *NameString(const FxName &name)
{
    if (name.entry)
        return *name.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry;
}

static __forceinline bool HasName(const FxAnimGroup &group, const FxName &name)
{
    bool result = NameString(group.name) == *name.entry;
    return result;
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

} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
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
} // namespace Face
} // namespace OC3Ent

// FUNCTION: 0x00A0A1A0
void OC3Ent::Face::FxAnimGroupNode::CopyConstruct(FxAnimGroupNode *dest, const FxAnimGroupNode &source)
{
    new (&dest->group) FxAnimGroup(source.group);
    if (dest)
    {
        dest->next = source.next;
        dest->prev = source.prev;
    }
}

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A0A210
void FUN_00A0A210()
{
    if (!FxActor::actorList)
    {
        FxList<FxActor *> *list = static_cast<FxList<FxActor *> *>(FxAlloc(sizeof(FxList<FxActor *>)));
        FxActor::actorList = list;
        if (list)
        {
            list->head = 0;
            list->count = 0;
        }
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

// FUNCTION: 0x00A0A2A0
template <> FxList<FxActor *>::Iterator FxList<FxActor *>::Find(FxActor *const &value)
{
    Iterator it = Begin();
    Iterator end = End();
    for (; it != end; ++it)
        if (*it == value)
            return it;
    return it;
}

// Folded with FxList<FxActor *>::Find at 0x00A0A2A0.
template <> FxList<FxRefString *>::Iterator FxList<FxRefString *>::Find(FxRefString *const &value)
{
    Iterator it = Begin();
    Iterator end = End();
    for (; it != end; ++it)
        if (*it == value)
            return it;
    return it;
}

// FUNCTION: 0x00A0A320
template <> void FxList<FxActor *>::PushBack(FxActor *const &value)
{
    if (!head)
    {
        FxListNode<FxActor *> *n = static_cast<FxListNode<FxActor *> *>(FxAlloc(sizeof(*n)));
        head = n;
        if (n)
        {
            n->next = 0;
            n->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }
    FxListNode<FxActor *> *sentinel = head;
    FxListNode<FxActor *> *node = static_cast<FxListNode<FxActor *> *>(FxAlloc(sizeof(*node)));
    FxActor *item = (FxActor *const volatile &)value;
    FxListNode<FxActor *> *prev = sentinel->prev;
    if (node)
    {
        node->element = item;
        node->next = sentinel;
        node->prev = prev;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++count;
}

// Folded with FxList<FxActor *>::PushBack at 0x00A0A320.
template <> void FxList<FxActorInstance *>::PushBack(FxActorInstance *const &value)
{
    if (!head)
    {
        FxListNode<FxActorInstance *> *n = static_cast<FxListNode<FxActorInstance *> *>(FxAlloc(sizeof(*n)));
        head = n;
        if (n)
        {
            n->next = 0;
            n->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }
    FxListNode<FxActorInstance *> *sentinel = head;
    FxListNode<FxActorInstance *> *node = static_cast<FxListNode<FxActorInstance *> *>(FxAlloc(sizeof(*node)));
    FxActorInstance *item = (FxActorInstance *const volatile &)value;
    FxListNode<FxActorInstance *> *prev = sentinel->prev;
    if (node)
    {
        node->element = item;
        node->next = sentinel;
        node->prev = prev;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++count;
}

static inline void SerializeAnimGroup(FxAnimGroup *element, FxArchive &arc)
{
    element->Serialize(arc);
}

static inline void SwapActorUint(unsigned int &a, unsigned int &b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A0A390
template <> FxArchive &FxArray<FxAnimGroup>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        arc.operator<<(version.value);
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeAnimGroup(data + i, arc);
    }
    if (!saving)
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
        FxAnimGroup *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        SwapActorUint(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

template <> void FxList<FxActor *>::RemoveAll();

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
            if (it != end && (*it)->name == name)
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

static __forceinline void DestroyActors(FxList<FxActor *> *actors)
{
    if (actors)
    {
        actors->RemoveAll();
        if (actors->head)
        {
            FxFree(actors->head, sizeof(*actors->head));
            actors->head = 0;
        }
    }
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

// FUNCTION: 0x00A0A870
template <> void FxList<FxActor *>::Destroy()
{
    RemoveAll();
    if (head)
    {
        FxFree(head, sizeof(*head));
        head = 0;
    }
}

// FUNCTION: 0x00A0A8A0
template <> void FxList<FxActor *>::Remove(Iterator pos)
{
    FxListNode<FxActor *> *node = pos.node;
    if (node != head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        FxFree(node, sizeof(*node));
        --count;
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
    unsigned int numGroups = animGroups.count;
    unsigned int index = FindAnimGroupIndex(group.name, numGroups);
    if (index == (unsigned int)-1)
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
    FxAnimGroupNode *node = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(FxAnimGroupNode)));
    FxAnimGroupNode *previous = position.node->prev;
    {
        FxAnimGroupNode copy(group, position.node, previous);
        FxAnimGroupNode::CopyConstruct(node, copy);
    }
    node->prev->next = node;
    node->next->prev = node;
    _ReadWriteBarrier();
    ++count;
    return Iterator(node);
}

// FUNCTION: 0x00A0A5A0
template <> void FxList<FxActor *>::RemoveAll()
{
    if (head)
    {
        FxListNode<FxActor *> *node = head->next;
        while (node != head)
        {
            FxListNode<FxActor *> *old = node;
            node = node->next;
            FxFree(old, sizeof(*old));
        }
        FxFree(head, sizeof(*head));
        head = 0;
        count = 0;
    }
}

// FUNCTION: 0x00A0AAF0
bool FxActor::RemoveActor(FxActor *actor)
{
    if (actorList && actor)
    {
        FxList<FxActor *>::Iterator found = actorList->Find(actor);
        FxList<FxActor *> *list = actorList;
        list->End();
        FxList<FxActor *>::Iterator it((FxListNode<FxActor *> *volatile &)found.node);
        if (it.node != list->head)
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
    if (it != end)
    {
        while (it != end)
        {
            if (*it == instance)
                break;
            ++it;
            if (it == end)
                return;
        }
        FxListNode<FxActorInstance *> *node = it.node;
        if (node != instances.head)
        {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            FxFree(node, sizeof(*node));
            --instances.count;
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
        unsigned int count = animGroups.count;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (HasName(animGroups.data[i], FxAnimGroup::Default))
            {
                defaultGroup = animGroups.data[i];
                animGroups.Remove(i);
                break;
            }
        }
    }

    if (arc.IsLoading() && version < 3)
    {
        unsigned int count = 0;
        arc.operator<<(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            FxName unused;
            arc << unused;
        }
    }

    int mode = arc.mode;
    if (((mode == 0 || mode == 1) && version >= 1) || mode == 4 || mode == 2 || mode == 3)
        phonemeMap.Serialize(arc);
}

// FUNCTION: 0x00A0AEF0
void __fastcall DestroyAnimGroupList(FxAnimGroupList *list)
{
    list->FxAnimGroupList::~FxAnimGroupList();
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
    for (; it != end; it = it->next)
        if (it->group.name == name)
            goto found;
    if (it == end)
    {
        if (result)
            *result = 1;
        return false;
    }
found:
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
    if (it != animGroupList.head)
    {
        it->prev->next = it->next;
        it->next->prev = it->prev;
        it->FxAnimGroupNode::~FxAnimGroupNode();
        FxFree(it, sizeof(FxAnimGroupNode));
        --animGroupList.count;
    }
    if (result)
        *result = 3;
    return true;
}

FxClass *FUN_00A0B410();

// FUNCTION: 0x00A0B520
FxClass *FxActor::vf00()
{
    FxClass *type = g_fxActorClass;
    if (!type)
        g_fxActorClass = type = FUN_00A0B410();
    return type;
}

// FUNCTION: 0x00A0B540
void FxActor::vf04()
{
    FxClass *type = g_fxActorClass;
    if (!type)
        g_fxActorClass = type = FUN_00A0B410();
    type->GetCurrentVersion();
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

} // namespace Face
} // namespace OC3Ent

bool OC3Ent::Face::FxActor::deleteRemovedActors = true;
OC3Ent::Face::FxList<OC3Ent::Face::FxActor *> *OC3Ent::Face::FxActor::actorList;

OC3Ent::Face::FxName OC3Ent::Face::FxActor::defaultActorName;
