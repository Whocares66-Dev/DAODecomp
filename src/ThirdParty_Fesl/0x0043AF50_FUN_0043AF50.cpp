#include <string.h>
#include "Stub.h"
struct FeslTagOwner;
struct FeslIterator
{
    FeslTagOwner *owner;
    int index;
    bool flag;
    bool FUN_004261B0(struct Achievement *);
};
struct FeslChunkFlag : FeslIterator
{
    FeslChunkFlag(FeslTagOwner *);
};
struct FeslDate
{
    virtual void f0();
    virtual void Set(const char *);
};
struct Achievement
{
    int name[8];
    unsigned low, high;
    int valid, unk2C, count;
    FeslDate date;
    int pad38[2];
    int group[8];
    Achievement();
};
struct FeslObject;
struct FeslLookup
{
    int pad0[16];
    struct Element
    {
        int unk0[34];
    };
    Element *first;
    Element *last;
    int FUN_00437650(int);
    void *FUN_00439AD0(const char *) throw();
    void *FUN_00439C00(const char *) throw();
};
namespace Physics
{
struct MemoryReadStream
{
    int unk0[2];
    void vfunction8(const char *);
};
} // namespace Physics
extern int DAT_00AE56C0, DAT_00AE5674;
struct FeslObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual int Get();
    int name[8], unk24[8], unk44[8];
    int unk64;
    unsigned low, high;
    int valid, count, index;
    struct List
    {
        virtual void vf00();
        virtual void vf04();
        FeslObject *next;
        FeslObject *prev;
        Physics::MemoryReadStream allocator;
        __forceinline List()
        {
            memset(&next, 0, 8);
            allocator.vfunction8("EASTL list");
            next = (FeslObject *)&next;
            prev = next;
        }
    } list;
    __forceinline FeslObject() : low(0), high(0), valid(0)
    {

        ((char *)name)[0] = 0;
        ((char *)unk24)[0] = 0;
        ((char *)unk44)[0] = 0;
        index = -1;
    }
    ~FeslObject() throw();
    void FUN_00439480(const FeslObject *) throw();
    void *FUN_0041CE80(unsigned, int) throw();
    __forceinline void SetIndex(int i) throw();
};
void *__stdcall FUN_0041CE80(unsigned, int);
FeslObject *__fastcall FUN_00439480(FeslObject *, void *, const FeslObject *);
int __fastcall FUN_00437650(int *, int, int);
typedef void (*Callback)();
void __fastcall FUN_00438090(int *, int, Callback, int);
void FUN_00432020();
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual FeslLookup *Get() throw();
};
extern Manager *DAT_00C1D9E4;
struct Record
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual int Get();
    char name[32];
    char pad24[0x54];
    int index;
};
struct Records
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual Record *Find(const char *, unsigned, unsigned);
};
struct Owner : FeslLookup
{
    char pad48[0x48];
    Records records;
    struct Node
    {
        Node *next;
        Node *prev;
        FeslObject object;
    };
    Node *next;
    Node *prev;
    int unk9C;
    struct CallbackState
    {
        void FUN_00438090(Callback, int);
    } callback;
    void FUN_0043AF50(Stub *, int);
};
__forceinline void FeslObject::SetIndex(int i) throw()
{
    FeslLookup *context = DAT_00C1D9E4->Get();
    FeslLookup *group = (FeslLookup *)context->FUN_00439C00((char *)name);
    if (i >= 0 && i < group->last - group->first)
        index = i;
}
// Updates records from the supplied response, inserting missing records.
// FUNCTION: 0x0043AF50
void Owner::FUN_0043AF50(Stub *response, int unused)
{
    Owner *self = this;
    if (!response->IsDwordSet_0x20())
    {
        FeslChunkFlag it((FeslTagOwner *)response);
        Achievement a;
        while (it.FUN_004261B0(&a))
        {
            Record *r = records.Find((char *)a.group, a.low, a.high);
            if (r)
            {
                FeslLookup *lookup = (FeslLookup *)FUN_00439C00((char *)a.group);
                if (lookup)
                {
                    int *p = (int *)lookup->FUN_00439AD0((char *)a.name);
                    if (p)
                    {
                        int index = p[24];
                        if (r->Get() < index)
                            ((FeslObject *)r)->SetIndex(p[24]);
                    }
                }
            }
            else
            {
                FeslObject item;
                FeslLookup *lookup = (FeslLookup *)FUN_00439C00((char *)a.group);
                if (lookup)
                {
                    int *p = (int *)lookup->FUN_00439AD0((char *)a.name);
                    if (p)
                    {
                        strncpy((char *)item.name, (char *)a.group, 32);
                        item.SetIndex(p[24]);
                        item.low = a.low;
                        item.high = a.high;
                        item.valid = a.valid;
                        item.count = a.unk2C;
                        Node *list = (Node *)&next;
                        Node *node = (Node *)list->object.FUN_0041CE80(0x98, 0);
                        if (&node->object)
                            node->object.FUN_00439480(&item);
                        node->next = list;
                        node->prev = list->prev;
                        list->prev->next = node;
                        list->prev = node;
                    }
                }
            }
        }
        FeslLookup *context = DAT_00C1D9E4->Get();
        callback.FUN_00438090(FUN_00432020, context->FUN_00437650(0));
    }
    else
    {
        unsigned code = response->GetDword_0x20();
        FeslLookup *context = DAT_00C1D9E4->Get();
        callback.FUN_00438090(FUN_00432020, context->FUN_00437650(code));
    }
}
