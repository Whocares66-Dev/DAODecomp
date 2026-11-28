#include <string.h>
#include <new>
#include "Fesl/Allocator.h"

namespace Fesl
{

struct FeslDate
{
    virtual ~FeslDate() throw()
    {
    }
    unsigned char day, month;
    unsigned short year;
};
struct FeslDateTime : FeslDate
{
    unsigned char hour, minute, second;
    FeslDateTime() throw();
};
} // namespace Fesl

struct FeslAlloc
{
    void FUN_0041CE70(const char *name) throw();
    void *FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void *memory, int size);
    int unk0;
};
struct Links
{
    Links *next, *prev;
    __forceinline Links()
    {
        memset(this, 0, sizeof(*this));
    }
};
struct List
{
    Links head;
    FeslAlloc allocator;
    __forceinline List() throw()
    {
        allocator.FUN_0041CE70("EASTL list");
        head.next = &head;
        head.prev = &head;
    }
};
struct History
{
    virtual void vf00();
    List history;
};
struct Context
{
    unsigned words[4];
    __forceinline Context()
    {
        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
    }
};
struct Item
{
    virtual void vf00();
    virtual const char *Name();
    char group[32], name[32];
    int count;
    Context context;
    Fesl::FeslDateTime date;
    History history;

    __forceinline Item() throw()
    {
        group[0] = 0;
        name[0] = 0;
        count = 0;
    }
    Item(const Item &) throw();
    void FUN_00438FB0() throw();
};
struct ItemNode : Links
{
    Item value;
    unsigned padding;
};
struct FeslList
{
    virtual void Destroy(int);
    virtual int Size();
    virtual Item *Find(const char *);
    virtual Item *At(int);
    List items;
};
__forceinline void Append(List &items, const Item &value)
{
    ItemNode *node = (ItemNode *)items.allocator.FUN_0041CE80(sizeof(ItemNode), 0);
    new (&node->value) Item(value);
    node->next = &items.head;
    node->prev = items.head.prev;
    items.head.prev->next = node;
    items.head.prev = node;
}
struct Elem
{
    unsigned words[8];
};
struct Vector
{
    Elem *begin, *end, *capacity;
    FeslAlloc alloc;
    void FUN_00438ED0(Elem *, Elem *);
    __forceinline ~Vector() throw()
    {
        FUN_00438ED0(begin, end);
        if (begin)
            alloc.FUN_0041CEC0(begin, (capacity - begin) * sizeof(Elem));
    }
};
struct RecordBase
{
    virtual ~RecordBase() throw()
    {
    }
    Vector values;
    int unk14;
    char group[32];
    int unk38;
};
struct Record : RecordBase
{
    char name[32];
    int unk5C, unk60, count;
    Fesl::FeslDateTime date;
    bool active;
    Record(const Record &) throw();
    __forceinline ~Record() throw()
    {
    }
};
struct FeslLookup
{
    Record *FUN_00439AD0(const char *);
};
struct Group
{
    int pad0[4];
    FeslLookup lookup;
    int pad14[20];
};
struct FixedPool
{
    void *head;
    FeslAlloc allocator;
    char *begin, *end;
    unsigned stride;
    void FUN_00421070(char *, unsigned, unsigned, unsigned, int);
    __forceinline void Init(char *data)
    {
        head = 0;
        allocator.FUN_0041CE70("EASTL fixed_pool");
        FUN_00421070(data, 1200, 24, 4, 0);
        begin = data;
        end = data + 1200;
        stride = 24;
    }
};
struct Node;
struct Tree
{
    int unk0[3];
    Node *root;
    int pad10[7];
    Tree(const FixedPool &) throw();
    int *FUN_0043BF50(Item *const *);
    void FUN_00438600(Node *);
};
struct Results
{
    virtual void vf00();
    Tree tree;
    unsigned buffer[306];
    __forceinline Results(FixedPool &pool) throw() : tree(InitPool(pool))
    {
    }
    __forceinline FixedPool &InitPool(FixedPool &pool)
    {
        pool.Init((char *)buffer);
        return pool;
    }
    __forceinline ~Results() throw()
    {
        tree.FUN_00438600(tree.root);
    }
};
struct State
{
    virtual void vf00();
    virtual void vf04();
    virtual int Status();
};
State *FUN_0041E260();
int FUN_0041E7B0(int, int, int);
struct Listener
{
    void FUN_00432070(FeslList *, int, Results *);
};
struct ServiceContext
{
    int pad0[14];
    int status;
    void FUN_0043D000(Record *);
};
struct Request
{
    unsigned words[16];
    Request() throw();
    void FUN_004244C0() throw();
};
struct FeslObject;
struct Callback;
struct Dispatcher
{
    virtual void vf00();
    virtual void vf04();
    virtual void Submit(Request *, const Callback &, FeslList *, unsigned);
};
struct Service
{
    virtual Dispatcher *GetDispatcher();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void Build(Request *, const Context *, const char *const *, unsigned, void *);
};
struct Hub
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
    virtual ServiceContext *GetContext();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual Service *GetService();
};
extern Hub *DAT_00C1D9E4;
struct FeslObject
{
    int pad0[4], unk10[37];
    Listener **firstListener, **endListener;
    int padAC[11];
    Listener *listener;
    int nesting;
    Group *firstGroup, *endGroup;
    void FUN_0043D390(void *, int);
    void FUN_0043E900(const Context *, const char *const *, unsigned);
};
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (FeslObject::*Method)(void *, int);
void FUN_00431FA0(Callback *, void *, int);
struct Callback
{
    void (*invoke)(Callback *, void *, int);
    FeslObject *object;
    unsigned words[4];
    __forceinline Callback()
    {
    }
    __forceinline Callback(FeslObject *target, Method m)
    {
        Callback storage;
        memset(storage.words, 0, sizeof(storage.words));
        memcpy(storage.words, &m, sizeof(m));
        invoke = FUN_00431FA0;
        object = target;
        memcpy(words, storage.words, sizeof(words));
    }
};
static __forceinline void CopyName(char *out, const char *in)
{
    if (!in)
        out[0] = 0;
    else
        strncpy(out, in, 32);
}

// Collects matching achievements, updates local records and dispatches or
// reports the request.
// FUNCTION: 0x0043E900
void FeslObject::FUN_0043E900(const Context *context, const char *const *names, unsigned count)
{
    unsigned local[sizeof(Record) / 4];
    FeslList *list = (FeslList *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(FeslList), 2);
    if (list)
        list->FeslList::FeslList();
    for (unsigned i = 0; i < count; ++i)
    {
        Item &item = *(Item *)local;
        item.Item::Item();
        const char *key = names[i];
        Group *g = firstGroup;
        Group *end = endGroup;
        for (; g != end; ++g)
        {
            Record *entry = g->lookup.FUN_00439AD0(key);
            if (entry)
            {
                CopyName(item.name, entry->name);
                CopyName(item.group, entry->group);
                if (context)
                    item.context = *context;
                Append(list->items, item);
                break;
            }
        }
        item.FUN_00438FB0();
    }
    unsigned resultStorage[sizeof(Results) / sizeof(unsigned)];
    Results &results = *(Results *)resultStorage;
    {
        FixedPool pool;
        results.Results::Results(pool);
    }
    for (int i = 0; i < list->Size(); ++i)
    {
        Item *selected = list->At(i);
        const char *key = selected->Name();
        Record *entry;
        Group *g = firstGroup;
        Group *end = endGroup;
        for (; g != end; ++g)
        {
            entry = g->lookup.FUN_00439AD0(key);
            if (entry)
                goto found;
        }
        entry = 0;
    found:
        Record &record = *(Record *)local;
        record.Record::Record(*entry);
        if (record.active)
        {
            if (record.count == 0)
            {
                Hub *hub = DAT_00C1D9E4;
                record.count = 1;
                hub->GetContext()->FUN_0043D000(&record);
            }
            else
            {
                Item *keyItem = selected;
                *results.tree.FUN_0043BF50(&keyItem) = -712;
            }
        }
        record.Record::~Record();
    }
    bool offline = true;
    if (FUN_0041E260())
        offline = FUN_0041E260()->Status() != 5 && FUN_0041E260()->Status() != 4;
    if (offline)
    {
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        DAT_00C1D9E4->GetContext()->status = 0;
        ++nesting;
        Listener **end = endListener;
        for (Listener **it = firstListener; it != end; ++it)
        {
            if (*it)
                (*it)->FUN_00432070(list, 0, &results);
        }
        if (listener)
            listener->FUN_00432070(list, 0, &results);
        --nesting;
        list->Destroy(0);
        Fesl::Allocator::GetInstance()->vf08_Free(list, 2);
        results.Results::~Results();
        return;
    }
    else
    {
        Request &request = *(Request *)local;
        request.Request::Request();
        DAT_00C1D9E4->GetService()->Build(&request, context, names, count, unk10);
        Method m = &FeslObject::FUN_0043D390;
        Dispatcher *dispatcher = DAT_00C1D9E4->GetService()->GetDispatcher();
        dispatcher->Submit(&request, Callback(this, m), list, 10000);
        request.FUN_004244C0();
    }
    results.Results::~Results();
}
