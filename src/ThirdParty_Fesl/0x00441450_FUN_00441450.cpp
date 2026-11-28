#include "Fesl/FeslDate.h"
#include "Fesl/Allocator.h"
#include <string.h>

__forceinline Fesl::FeslDate::~FeslDate()
{
}

namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics
#include "Stub.h"
namespace Fesl
{
struct FeslDateTime : FeslDate
{
    FeslDateTime();
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
struct FeslTagOwner : Stub
{
};
struct FeslChunkFlag
{
    FeslTagOwner *owner;
    int index;
    bool flag;
    unsigned key[8];
    FeslChunkFlag(FeslTagOwner *);
    bool FUN_00421FF0(void *);
};
struct FeslInterface
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Read(const char *, char *, unsigned);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual int Begin();
    virtual bool Next(int *, char *, unsigned);
    unsigned pad[18];
    void FUN_0041D1B0();
};
struct FeslObject
{
    unsigned name[8];
    int id;
    unsigned key[8];
    unsigned fields[19];
    FeslObject();
};
struct Elem
{
    unsigned words[8];
};

void *__stdcall FUN_0041CE80(unsigned, int);
__forceinline void *Allocate(Physics::MemoryReadStream *a, unsigned n, int v)
{
    return ((void *(__thiscall *)(Physics::MemoryReadStream *, unsigned, int))FUN_0041CE80)(a, n, v);
}
__forceinline void Release(Physics::MemoryReadStream *a, void *p, int n);
void __stdcall FUN_0041CEC0(void *, int);
__forceinline void Release(Physics::MemoryReadStream *a, void *p, int n)
{
    ((void(__thiscall *)(Physics::MemoryReadStream *, void *, int))FUN_0041CEC0)(a, p, n);
}
extern char DAT_00C1DA14;
extern char DAT_00C1DA15;
struct FeslBuffer
{
    char *first;
    char *last;
    char *end;
    Physics::MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
    __forceinline void InitRange(char *source, char *finish)
    {
        unsigned count = (unsigned)(finish - source) + 1;
        if (count > 1)
        {
            first = (char *)Allocate(&alloc, count, 0);
            last = first;
            end = first + count;
        }
        else
        {
            first = &DAT_00C1DA14;
            last = &DAT_00C1DA14;
            end = &DAT_00C1DA15;
        }
        char *dst = first;
        memmove(dst, source, (unsigned)(finish - source));
        last = finish + (dst - source);
        *last = 0;
    }
};
extern void *DAT_00AE56F8;
extern void *DAT_00AE5708;
struct FeslLookup
{
    void *unk0;
    Elem *first;
    Elem *last;
    Elem *end;
    Physics::MemoryReadStream alloc;
    unsigned unk14;
    unsigned name[8];
    FeslBuffer *display;
    __forceinline FeslLookup()
    {
        unk0 = &DAT_00AE56F8;
        first = 0;
        last = 0;
        end = 0;
        alloc.vfunction8("EASTL vector");
        ((Stub *)&alloc)->NoOp_4("EASTL vector_map");
        ((char *)name)[0] = 0;
        display = 0;
        unk0 = &DAT_00AE5708;
    }
    void FUN_00438ED0(Elem *, Elem *);
    void *FUN_00439C00(const char *);
    void *FUN_00439AD0(const char *);
    bool FUN_00439950(const char *, char *, unsigned);
    void FUN_0043C190(const FeslLookup *);
    void FUN_0043C1F0(const char *, const char *);
};
struct FeslRecord : FeslLookup
{
    unsigned key[8];
    int unk5C;
    int unk60;
    int unk64;
    unsigned dateStorage[3];
    bool unk74;
    __forceinline Fesl::FeslDateTime &Date()
    {
        return *(Fesl::FeslDateTime *)dateStorage;
    }
    __forceinline FeslRecord()
    {
        Date().FeslDateTime::FeslDateTime();
    }
};
extern void *DAT_00AE56F8;
extern void *DAT_00AE5708;
extern char DAT_00C1DA14;
extern char DAT_00C1DA15;
extern const char *DAT_00BF1E14;
struct ListNode
{
    ListNode *next;
    ListNode *prev;
    FeslBuffer value;
};
struct FUN_00424420_Type
{
    unsigned words[16];
    FUN_00424420_Type();
    void FUN_004244C0();
};
#pragma pack(push, 4)
struct RequestKey
{
    __int64 id;
    int type;
    unsigned unkC;
};
#pragma pack(pop)
struct FeslService
{
    virtual void *Service0();
    virtual void vf04();
    virtual __int64 GetId();
    virtual void vf0C();
    virtual void Build(void *, RequestKey *, int, void *, int, int);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Free(void *, int);
    virtual void vf24();
    virtual FeslService *Service28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int *Service3C();
    virtual void vf40();
    virtual void vf44();
    virtual FeslService *Service48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual FeslService *Service60();
};
extern FeslService *DAT_00C1D9E4;
struct ErrorLookup
{
    int FUN_00437650(int);
};
struct FeslContext
{
    unsigned pad0[18];
    int status;
    int error;
    unsigned pad50[44];
    ListNode *names;
    int unk104;
    Physics::MemoryReadStream alloc;
    void *FUN_00439C00(const char *);
    void FUN_00441330(const FeslRecord &);
    void FUN_0043D000(const FeslRecord *);
    __declspec(noalias) void FUN_00440600(void **, int *);
    void FUN_0043D0E0(void *, int);
    void FUN_00441450(FeslTagOwner *, int);
};
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (FeslContext::*MemberCallback)(void *, int);
struct FUN_00433700_Class
{
    void FUN_00433700(FUN_00424420_Type *, FeslContext *, MemberCallback, int, int);
};

// Reconciles returned records and their fields, then schedules the follow-up
// request.
// FUNCTION: 0x00441450
void FeslContext::FUN_00441450(FeslTagOwner *reply, int unused)
{
    if (!reply->IsDwordSet_0x20())
    {
        FeslChunkFlag iter(reply);
        FeslObject result;
        int count;
        while (iter.FUN_00421FF0(&result))
        {
            bool added = false;
            FeslRecord record;
            ((char *)record.key)[0] = 0;
            record.unk5C = -1;
            record.unk60 = -1;
            record.unk64 = 0;
            record.unk74 = false;
            FeslLookup *group = (FeslLookup *)FUN_00439C00((char *)result.name);
            FeslRecord *old = group ? (FeslRecord *)group->FUN_00439AD0((char *)result.key) : 0;
            if (!old)
            {
                added = true;
                strncpy((char *)record.name, (char *)result.name, 32);
                strncpy((char *)record.key, (char *)result.key, 32);
            }
            else
            {
                record.FUN_0043C190(old);
                strcpy((char *)record.key, (char *)old->key);
                record.unk5C = old->unk5C;
                record.unk60 = old->unk60;
                record.unk64 = old->unk64;
                record.Date() = old->Date();
                record.unk74 = old->unk74;
                _stricmp((char *)result.name, (char *)record.name);
            }
            unsigned value[8];
            count = ((FeslInterface *)result.fields)->Begin();
            while (((FeslInterface *)result.fields)->Next(&count, (char *)iter.key, 32))
            {
                ((FeslInterface *)result.fields)->Read((char *)iter.key, (char *)value, 32);
                record.FUN_0043C1F0((char *)iter.key, (char *)value);
            }
            record.FUN_00439950(DAT_00BF1E14, (char *)value, 32);
            Physics::MemoryReadStream allocator;
            const char *label = allocator.vfunction8("EASTL basic_string");
            FeslBuffer text;
            text.first = 0;
            text.last = 0;
            text.end = 0;
            text.alloc.vfunction8(label);
            text.InitRange((char *)value, (char *)value + strlen((char *)value));
            ListNode *head = names;
            ListNode *node = (ListNode *)Allocate(&alloc, 24, 0);
            FeslBuffer *target = &node->value;
            if (target)
            {
                target->first = 0;
                target->last = 0;
                target->end = 0;
                target->alloc.vfunction8((const char *)&text.alloc);
                target->FUN_00433270(text.first, text.last);
            }
            node->next = head;
            node->prev = head->prev;
            head->prev->next = node;
            head->prev = node;
            record.display = &names->value;
            record.unk60 = result.id;
            if (added)
                FUN_00441330(record);
            else
                FUN_0043D000(&record);
            if (text.end - text.first > 1 && text.first)
                Release(&text.alloc, text.first, text.end - text.first);
            record.Date().FeslDate::~FeslDate();
            record.unk0 = &DAT_00AE56F8;
            ((FeslLookup *)&record.first)->FUN_00438ED0(record.first, record.last);
            if (record.first)
                Release(&record.alloc, record.first, (record.end - record.first) * sizeof(Elem));
        }
        count = 0;
        void *data = 0;
        FUN_00440600(&data, &count);
        FUN_00424420_Type request;
        RequestKey key;
        key.id = 0;
        key.type = 0;
        key.id = DAT_00C1D9E4->Service48()->Service28()->GetId();
        key.type = 1;
        FeslService *service = DAT_00C1D9E4->Service60();
        service->Build(&request, &key, 1, data, count, 0);
        ((FUN_00433700_Class *)DAT_00C1D9E4->Service60()->Service0())
            ->FUN_00433700(&request, this, &FeslContext::FUN_0043D0E0, 0, 10000);
        ((FeslService *)Fesl::Allocator::GetInstance())->Free(data, 2);
        request.FUN_004244C0();
        ((FeslInterface *)result.fields)->FUN_0041D1B0();
    }
    else
    {
        status = 5;
        unsigned code = reply->GetDword_0x20();
        ErrorLookup *lookup = (ErrorLookup *)DAT_00C1D9E4->Service3C();
        error = lookup->FUN_00437650(code);
    }
}
