#include <string.h>

namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const char *) throw();
};
} // namespace Physics

struct FeslAllocator
{
    Physics::MemoryReadStream storage;
    int unk4;

    void set_name(const char *) throw();
    void FUN_0041CEC0(void *, int);
};

namespace eastl
{
template <class T> struct vector
{
    T *first;
    T *last;
    T *end;
    FeslAllocator alloc;

    void FUN_00438ED0(T *, T *);

    __forceinline vector() throw() : first(0), last(0), end(0)
    {
        alloc.storage.vfunction8("EASTL vector");
        alloc.set_name("EASTL vector_map");
    }

    __forceinline ~vector() throw()
    {
        FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * sizeof(T));
    }
};
} // namespace eastl

namespace Fesl
{
struct FeslDate
{
    virtual ~FeslDate() throw()
    {
    }
    int pad4[2];
};

struct FeslDateTime : FeslDate
{
    FeslDateTime() throw();
};
} // namespace Fesl

struct Elem
{
    char data[32];
};

struct Text32
{
    char first;
    unsigned storage[7];

    __forceinline void assign(const char *src)
    {
        if (!src)
            first = 0;
        else
            strncpy(reinterpret_cast<char *>(this), src, sizeof(*this));
    }
};

// The two vftables identify the base and derived record types.
struct Type_00AE56F8
{
    eastl::vector<Elem> fields;
    Text32 text;
    int unk38;

    __forceinline Type_00AE56F8() throw()
    {
        text.first = 0;
        unk38 = 0;
    }
    __forceinline virtual ~Type_00AE56F8() throw()
    {
    }
};

struct Type_00AE5708 : Type_00AE56F8
{
    Text32 name;
    int unk5C, unk60, unk64;
    Fesl::FeslDateTime date;
    bool valid;

    __forceinline Type_00AE5708() throw()
    {
        name.first = 0;
        unk5C = -1;
        unk60 = -1;
        unk64 = 0;
        valid = false;
    }
    __forceinline ~Type_00AE5708() throw()
    {
    }
};

struct Input
{
    char name[32];
    char text[32];
    int value;
};

struct FUN_00441330_Obj
{
    char pad0[0x38];
    int unk38, unk3C;
    unsigned positiveCount, totalCount;
    int unk48, unk4C;

    void FUN_00441330(const Type_00AE5708 &) throw();
    int FUN_00437650(int) throw();
    int FUN_004419B0(const Input *, unsigned);
};

// Validates both strings in each record, counts positive values, and inserts
// the records.
// FUNCTION: 0x004419B0
int FUN_00441330_Obj::FUN_004419B0(const Input *input, unsigned count)
{
    positiveCount = 0;
    totalCount = count;
    for (unsigned i = 0; i < count; ++i)
    {
        Type_00AE5708 record;
        const char *name = input[i].name;
        const char *text = input[i].text;
        if (!input[i].name[0])
        {
            unk38 = -720;
            unk4C = -720;
            unk48 = 5;
            return -720;
        }
        record.name.assign(name);
        record.valid = true;
        if (!input[i].text[0])
        {
            unk4C = FUN_00437650(-720);
            unk48 = 5;
            return -720;
        }
        record.text.assign(text);
        record.unk5C = input[i].value;
        if (record.unk5C > 0)
            ++positiveCount;
        FUN_00441330(record);
    }
    return 0;
}
