// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

inline GASFnCall::~GASFnCall()
{
}

// Invokes a property setter with one value, or logs a missing setter.
// From src/ThirdParty_Scaleform/0x00984C40_FUN_00984C40.cpp
// FUNCTION: 0x00984C40
void GASValue::SetPropertyValue(GASEnvironment *env, GASObjectInterface *object, const GASValue &value)
{
    if (IsProperty())
    {
        if (env)
        {
            if (!V.pProperty->SetterMethod.IsNull())
            {
                GASValue result;
                env->Push(value);
                V.pProperty->SetterMethod.Invoke(GASFnCall(&result, object, env, 1, env->GetTopIndex()));
                env->Drop1();
            }
            else if (env->IsVerboseActionErrors())
                env->LogScriptError("Error: setter method is null.");
        }
    }
}

#include "gfx/GMemory.h"
#include <string.h>

class FUN_00986080_Class
{
  public:
    void *data;
    unsigned unk4;
    unsigned unk8;
    void FUN_00986080(unsigned);
};
// Resizes the allocation in units of 0x68 bytes, subject to its flags.
// From src/ThirdParty_Scaleform/0x00986080_FUN_00986080.cpp
// FUNCTION: 0x00986080
void FUN_00986080_Class::FUN_00986080(unsigned count)
{
    unsigned n = count;
    unsigned flags = unk8 >> 30;
    if (flags)
    {
        if (((unsigned char)(flags >> 1) & 1) != 0)
        {
            if (n < (unk8 & 0x3fffffff))
                return;
        }
        if (flags & 1)
        {
            if (!n)
                return;
        }
    }
    unk8 = (unk8 & 0xc0000000) | n;
    if (!n)
    {
        if (data)
            GMemory::Free(data);
        data = 0;
        return;
    }
    n *= 0x68;
    if (data)
        data = GMemory::Realloc(data, n);
    else
    {
        data = GMemory::Alloc(n);
        memset(data, 0, count * 0x68);
    }
}

struct Buffer;
struct Ref;

struct FormatRef
{
    Ref *ptr;

    __forceinline FormatRef() : ptr(0)
    {
    }
};

struct Entry
{
    int start;
    int count;
    Ref *format;

    __forceinline bool Contains(int value) const
    {
        return value >= start && value <= start + count - 1;
    }
};

struct IndexRange;
struct IndexResult
{
    IndexRange *owner;
    int index;
    __forceinline Entry &operator*() const;
    __forceinline bool Valid() const;
    __forceinline void Next();
};

struct IndexRange
{
    Entry *entries;
    unsigned count;
    IndexResult FUN_00986DF0(int value);
    __forceinline Entry &At(int i)
    {
        return entries[i];
    }
};

__forceinline Entry &IndexResult::operator*() const
{
    return owner->At(index);
}

__forceinline bool IndexResult::Valid() const
{
    return index >= 0 && (unsigned)index < owner->count;
}

__forceinline void IndexResult::Next()
{
    if (index < (int)owner->count)
        ++index;
}

struct TextRun
{
    const wchar_t *text;
    unsigned start;
    unsigned length;
    FormatRef format;

    __forceinline TextRun() : text(0), start(0), length(0), format()
    {
    }
};

struct FUN_009876B0
{
    TextRun run;
    IndexRange *range;
    IndexResult result;
    Buffer *buffer;
    int offset;

    FUN_009876B0(IndexRange *r, Buffer *source, int value);
};

// Positions a text cursor at the start of the containing range or just past the
// preceding range.
// From src/ThirdParty_Scaleform/0x009876B0_FUN_009876B0.cpp
// FUNCTION: 0x009876B0
FUN_009876B0::FUN_009876B0(IndexRange *r, Buffer *source, int value)
    : range(r), result(r->FUN_00986DF0(value)), buffer(source), offset(0)
{
    if (result.Valid())
    {
        if (!(*result).Contains(value))
        {
            if (value > (*result).start)
            {
                offset = (*result).start;
                offset += (*result).count;
                result.Next();
            }
        }
        else
        {
            offset = (*result).start;
        }
    }
}
