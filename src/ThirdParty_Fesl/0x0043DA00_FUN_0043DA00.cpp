#include <string.h>
struct Achievement;
struct Object;
namespace Physics
{
struct MemoryReadStream
{
    int unk0;
    MemoryReadStream *vfunction8(const char *) throw();
    void *FUN_0041CE80(unsigned, int) throw();
    void FUN_0041CEC0(void *, int) throw();
};
} // namespace Physics
struct FUN_0041CCF0
{
    void *owner;
    int index;
    FUN_0041CCF0(void *) throw();
    bool FUN_004222B0(void *) throw();
};
struct Stub
{
    bool IsDwordSet_0x20() throw();
};
struct Elem
{
    int data[8];
};
struct Range
{
    void FUN_00438ED0(Elem *, Elem *) throw();
};
struct FeslBufferBase
{
    virtual ~FeslBufferBase() throw()
    {
        ((Range *)&first)->FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * sizeof(Elem));
    }
    Elem *first;
    Elem *last;
    Elem *end;
    Physics::MemoryReadStream alloc;
    int unk14[18];
};
namespace Fesl
{
struct FeslDate
{
    virtual ~FeslDate() throw()
    {
    }
    int data[2];
};
struct FeslDateTime : FeslBufferBase
{
    int unk5C;
    int unk60;
    int count;
    FeslDate date;
    bool unk74;
    FeslDateTime() throw();
    FeslDateTime(const FeslDateTime &) throw();
    FeslDateTime(const Achievement &) throw();
    FeslDateTime &operator=(const FeslDateTime &) throw();
    void FUN_0043C3A0(const FeslDateTime &) throw();
};
} // namespace Fesl
struct Change
{
    int name[8];
    int type;
    int date[3];
    __forceinline Change() throw()
    {
        ((Fesl::FeslDateTime *)this)->Fesl::FeslDateTime::FeslDateTime();
    }
};
struct Node
{
    Node *next;
    Node *prev;
};
template <class T> struct ListBase
{
    virtual ~ListBase() throw()
    {
    }
};
struct List : ListBase<Achievement>
{
    virtual ~List() throw()
    {
        ((List *)&head)->FUN_0043A8C0();
    }
    virtual void FUN_0043FB10();
    virtual void FUN_00438280();
    virtual void FUN_00438D40();
    virtual void FUN_0043AED0();
    Node head;
    Physics::MemoryReadStream alloc;
    __forceinline List() throw()
    {
        memset(&head, 0, sizeof(head));
        alloc.vfunction8("EASTL list");
        head.prev = head.next = &head;
    }
    void FUN_0043A8C0() throw();
};
struct ObjectList : ListBase<Object>
{
    virtual ~ObjectList() throw();
    virtual void FUN_0043FB10();
    virtual void FUN_00438280();
    virtual void FUN_00438D40();
    virtual void FUN_0043AF10();
    Node head;
    Physics::MemoryReadStream alloc;
    __forceinline ObjectList() throw()
    {
        memset(&head, 0, sizeof(head));
        alloc.vfunction8("EASTL list");
        head.prev = head.next = &head;
    }
};
struct ChangeListsStorage
{
    int changed[4], removed[4], deleted[4], added[4];
    __forceinline ChangeListsStorage() throw()
    {
        ((List *)added)->List::List();
        ((List *)removed)->List::List();
        ((ObjectList *)changed)->ObjectList::ObjectList();
        ((ObjectList *)deleted)->ObjectList::ObjectList();
    }
    __forceinline ~ChangeListsStorage() throw()
    {
        ((ObjectList *)deleted)->ObjectList::~ObjectList();
        ((ObjectList *)changed)->ObjectList::~ObjectList();
        ((List *)removed)->List::~List();
        ((List *)added)->List::~List();
    }
};
struct Obj
{
    int unk0[0x13d];
    Obj *FUN_00439420() throw();
    void FUN_00438600(void *) throw();
};
template <class T> struct PoolBase
{
    virtual ~PoolBase() throw()
    {
    }
};
template <class T> struct Pool : PoolBase<T>
{
    virtual ~Pool() throw()
    {
        obj.FUN_00438600((void *)obj.unk0[3]);
    }
    virtual void FUN_004385C0();
    virtual void GetDword_0x18();
    virtual void FUN_0043A5D0();
    Obj obj;
    __forceinline Pool() throw()
    {
        obj.FUN_00439420();
    }
};
struct Lookup
{
    void *FUN_00439AD0(const char *) throw();
};
struct Record
{
    int unk0[4];
    Lookup lookup;
    int rest[20];
};
struct Entry
{
    int unk0[34];
};
struct Result
{
    int pad0[16];
    Entry *first;
    Entry *last;
};
struct Service
{
    Result *FUN_00439C00(const char *) throw();
    int FUN_00437650(int) throw();
};
struct Manager
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual Service *vf3C() throw();
};
extern Manager *DAT_00C1D9E4;
struct Achievement
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18() throw();
    int unk4[16];
    int count;
};
struct Object
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual int vf0C() throw();
    int unk10[29];
    int selected;
    void FUN_0043A470(int) throw();
    void FUN_00439480(const Object *) throw();
};
struct Dispatcher
{
    void FUN_004380E0(void (*callback)(), void *, int, void *) throw();
};
void FUN_00432070();
void FUN_00437BA0();
void FUN_00431FF0();
void FUN_00432030();
int FUN_0041E7B0(int, int, int) throw();
void __stdcall FUN_00438ED0(void *, void *) throw();
void __fastcall FUN_0043A900(Node *) throw();
inline ObjectList::~ObjectList() throw()
{
    FUN_0043A900(&head);
}

struct FeslObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual Achievement *vf2C(const char *) throw();
    virtual void vf30();
    virtual Object *vf34(const char *) throw();
    int unk4[39];
    Dispatcher dispatcher;
    int unkA4[15];
    Record *first;
    Record *last;
    void FUN_0043D000(void *) throw();
    Result *FUN_00439C00(const char *) throw();
    void FUN_0043DA00(Stub *, int) throw();
};
__forceinline Fesl::FeslDateTime *Find(FeslObject *self, const Change &change) throw()
{
    Record *r = self->first;
    Record *end = self->last;
    for (; r != end; ++r)
    {
        Fesl::FeslDateTime *found = (Fesl::FeslDateTime *)r->lookup.FUN_00439AD0((const char *)&change);
        if (found)
            return found;
    }
    return 0;
}
__forceinline int Count(Node *head) throw()
{
    int count = 0;
    for (Node *n = head->next; n != head; n = n->next)
        ++count;
    return count;
}
__forceinline void Append(List &list, Achievement *item) throw()
{
    Node *n = (Node *)list.alloc.FUN_0041CE80(0x80, 0);
    Fesl::FeslDateTime *payload = (Fesl::FeslDateTime *)(n + 1);
    if (payload)
        payload->Fesl::FeslDateTime::FeslDateTime(*item);
    n->next = &list.head;
    n->prev = list.head.prev;
    list.head.prev->next = n;
    list.head.prev = n;
}
__forceinline void Append(ObjectList &list, Object *item) throw()
{
    Node *n = (Node *)list.alloc.FUN_0041CE80(0x98, 0);
    Object *payload = (Object *)(n + 1);
    if (payload)
        payload->FUN_00439480(item);
    n->next = &list.head;
    n->prev = list.head.prev;
    list.head.prev->next = n;
    list.head.prev = n;
}
// Applies server changes and dispatches notifications for added and removed
// records.
// FUNCTION: 0x0043DA00
void FeslObject::FUN_0043DA00(Stub *input, int unused) throw()
{
    if (input->IsDwordSet_0x20())
        return;
    FUN_0041CCF0 state(input);
    struct IterationStorage
    {
        int copy[30];
        Change change;
    } storage;
    Change &change = storage.change;
    ChangeListsStorage lists;
    List &added = *(List *)lists.added;
    List &removed = *(List *)lists.removed;
    ObjectList &changed = *(ObjectList *)lists.changed;
    ObjectList &deleted = *(ObjectList *)lists.deleted;
    Pool<Achievement> pool1;
    Pool<Object> pool2;
    while (state.FUN_004222B0(&change))
    {
        bool add = change.type == 1;
        bool remove = change.type == 3 || change.type == 4;
        Fesl::FeslDateTime *found = Find(this, change);
        Fesl::FeslDateTime &copy = *(Fesl::FeslDateTime *)storage.copy;
        copy.Fesl::FeslDateTime::FeslDateTime(*found);
        if (found)
        {
            if (found->unk60 >= 0)
            {
                Result *r = FUN_00439C00((char *)found + 0x18);
                Object *o = vf34((char *)r + 0x18);
                if (add)
                {
                    int index = o->vf0C() + 1;
                    Service *service = DAT_00C1D9E4->vf3C();
                    Result *r = service->FUN_00439C00((char *)o + 4);
                    if (index >= 0 && index < r->last - r->first)
                        o->selected = index;
                    Append(changed, o);
                    ((Fesl::FeslDateTime *)((char *)&copy + 0x68))->operator=(*(Fesl::FeslDateTime *)&change.date);
                    copy.count = 1;
                    FUN_0043D000(&copy);
                }
                else if (remove)
                {
                    o->FUN_0043A470(o->vf0C() - 1);
                    Append(deleted, o);
                    copy.count = 0;
                    FUN_0043D000(&copy);
                }
            }
            else
            {
                bool newValue = *((bool *)found + 0x74);
                Achievement *a = vf2C((char *)found + 0x3c);
                if (add)
                {
                    int count = newValue ? 1 : a->vf18() + 1;
                    Append(added, a);
                    copy.count = count;
                    ((Fesl::FeslDateTime *)((char *)&copy + 0x68))->operator=(*(Fesl::FeslDateTime *)&change.date);
                    FUN_0043D000(&copy);
                    a->count = count;
                }
                else if (remove)
                {
                    int count = a->vf18();
                    if (!newValue)
                    {
                        --count;
                        a->count = count;
                    }
                    copy.count = count;
                    FUN_0043D000(&copy);
                    Append(removed, a);
                }
            }
        }
        copy.Fesl::FeslDateTime::~FeslDateTime();
    }
    if (Count(&added.head) > 0)
    {
        FUN_0041E7B0(0x41434849, 0x45564e47, 0);
        Service *target = DAT_00C1D9E4->vf3C();
        int code = target->FUN_00437650(0);
        dispatcher.FUN_004380E0(FUN_00432070, &added, code, &pool1);
    }
    if (Count(&removed.head) > 0)
    {
        FUN_0041E7B0(0x41434849, 0x45564e52, 0);
        Service *target = DAT_00C1D9E4->vf3C();
        int code = target->FUN_00437650(0);
        dispatcher.FUN_004380E0(FUN_00437BA0, &removed, code, &pool1);
    }
    if (Count(&changed.head) > 0)
    {
        FUN_0041E7B0(0x41434849, 0x45564e50, 0);
        Service *target = DAT_00C1D9E4->vf3C();
        int code = target->FUN_00437650(0);
        dispatcher.FUN_004380E0(FUN_00431FF0, &changed, code, &pool2);
    }
    if (Count(&deleted.head) > 0)
    {
        FUN_0041E7B0(0x41434849, 0x45564e44, 0);
        Service *target = DAT_00C1D9E4->vf3C();
        int code = target->FUN_00437650(0);
        dispatcher.FUN_004380E0(FUN_00432030, &deleted, code, &pool2);
    }
}
