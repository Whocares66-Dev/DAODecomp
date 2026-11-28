#include <string.h>
namespace Physics
{
struct MemoryReadStream
{
    MemoryReadStream *vfunction8(const char *);
};
} // namespace Physics
struct FeslBuffer
{
    char *begin, *current, *end;
    Physics::MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};
struct Range
{
    const char *first, *last;
    int unk8, unkC;
};
struct Record
{
    char data[100];
};
namespace Fesl
{
struct FeslDateTime
{
    char pad[0x18];
    char name[0x48];
    int unk60;
};
} // namespace Fesl
struct FUN_00440D80_Obj
{
    char pad[0x3c];
    int unk3C;
    void FUN_00440D80(const Fesl::FeslDateTime &);
};
namespace std
{
template <class T> struct vector
{
    T *first, *last, *end;
    int unkC;
    unsigned char unk10;
    void *FUN_00441250(Range *);
};
} // namespace std
Record *__cdecl FUN_00438970(Record *, Record *, Range *, unsigned char);
bool __cdecl FUN_00438210(const Range *, const Range *);
struct FeslAllocator
{
    void FUN_0041CEC0(void *, int);
};
struct FUN_00441330_Obj
{
    char pad[0xe0];
    std::vector<Record> records;
    void FUN_00441330(const Fesl::FeslDateTime &);
};
struct RecordRange
{
    Record *first;
    Record *second;
};
__forceinline RecordRange lookup(std::vector<Record> *vec, Range *key, Record *last)
{
    Record *pos = FUN_00438970(vec->first, last, key, vec->unk10);
    RecordRange result;
    if (pos != last && !FUN_00438210(key, (Range *)pos))
    {
        result.first = pos;
        result.second = pos + 1;
    }
    else
    {
        result.first = last;
        result.second = last;
    }
    return result;
}
// Finds or inserts a keyed record and copies its date-time value.
// FUNCTION: 0x00441330
void FUN_00441330_Obj::FUN_00441330(const Fesl::FeslDateTime &value)
{
    FUN_00441330_Obj *self = this;
    Physics::MemoryReadStream a;
    Physics::MemoryReadStream *p = a.vfunction8("EASTL basic_string");
    const char *s = value.name;
    FeslBuffer key;
    key.begin = 0;
    key.current = 0;
    key.end = 0;
    key.alloc.vfunction8((const char *)p);
    key.FUN_00433270(s, s + strlen(s));
    std::vector<Record> *vec = &records;
    Record *last = vec->last;
    RecordRange found = lookup(vec, (Range *)&key, last);
    Record *pos = found.first != found.second ? found.first : last;
    FUN_00440D80_Obj *out;
    if (pos == self->records.last)
    {
        out = (FUN_00440D80_Obj *)vec->FUN_00441250((Range *)&key);
        char *dst = (char *)out + 0x18;
        if (!s)
            *dst = 0;
        else
            strncpy(dst, s, 32);
    }
    else
        out = (FUN_00440D80_Obj *)((char *)pos + 16);
    out->unk3C = value.unk60 >= 0;
    out->FUN_00440D80(value);
    int size = key.end - key.begin;
    if (size > 1 && key.begin)
        ((FeslAllocator *)&key.alloc)->FUN_0041CEC0(key.begin, size);
}
