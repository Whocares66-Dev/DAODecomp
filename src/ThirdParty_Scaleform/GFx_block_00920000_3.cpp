#include <windows.h>
#include <stddef.h>
#include <string.h>

namespace GMemory
{
void __stdcall Free(void *);
}
struct RefObj
{
    char pad[12];
    volatile int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    char pad[3];
    RefObj *object;
    void FUN_00983360();
};
struct Text
{
    unsigned flags;
    int unk4, unk8;
    char data[1];
    int extra;
};
struct Wrapper
{
    Text **FUN_00990E20(void *);
};
struct Container
{
    RefObj *FUN_009803E0(char *, unsigned);
};
struct Context
{
    char pad[0x78];
    Container *container;
    void FUN_0093DA90(void *, Value *, int, char);
};
struct Movie
{
    virtual void *v0();
    virtual void *v1();
    virtual void *v2();
    virtual void *v3();
    virtual void *v4();
    virtual void *v5();
    virtual void *v6();
    virtual void *v7();
    virtual void *v8();
    virtual void *v9();
    virtual void *v10();
    virtual void *v11();
    virtual void *v12();
    virtual void *v13();
    virtual void *v14();
    virtual void *v15();
    virtual void *v16();
    virtual void *v17();
    virtual void *v18();
    virtual void *v19();
    virtual void *v20();
    virtual void *v21();
    virtual void *v22();
    virtual Context *v23();
    char pad[0x98];
    Wrapper *wrapper;
    char padA0[0x10];
    Text *text;
    Value value;
    void FUN_00920A60();
};
// Updates the stored value and forwards it to the context.

struct TypeObject;
struct TypeVtable
{
    void *a;
    void *b;
    int(__thiscall *getType)(TypeObject *);
};
struct TypeObject
{
    TypeVtable *vtable;
};
struct GASEnvironment;
struct GASValue
{
    bool FUN_00982F20(GASEnvironment *);
    double FUN_00983A20(GASEnvironment *);
};
struct Args
{
    int pad[2];
    TypeObject *object;
    int padC[3];
    GASEnvironment *env;
    int count;
};
GASValue *__fastcall FUN_00983430(Args *, void *, unsigned);
struct Selection
{
    char pad[0x24];
    unsigned first, last;
    __forceinline unsigned GetBegin() const
    {
        unsigned b = last, a = first;
        return a < b ? a : b;
    }
    __forceinline unsigned GetEnd() const
    {
        unsigned b = last, a = first;
        return b < a ? a : b;
    }
};
struct FUN_009989B0
{
    char pad[0x10];
    Selection *selection;
    char pad14[0x50];
    unsigned char flags;
    void run(unsigned, unsigned, bool);
};
struct TextData
{
    char pad[0x11c];
    FUN_009989B0 *editor;
};
struct TextField
{
    char pad[0x9c];
    TextData *text;
};
class GASTextFieldProto
{
  public:
    static void copyToClipboard(Args *);
};

typedef int(__thiscall *GetTypeFn)(void *);
struct Data
{
    int pad[4];
    GetTypeFn *vtable;
    Data *parent;
    int pad18[8];
    void *value;
};

// Walks parent links until it finds a value or a nonmatching parent type.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
class GFxArrayData
{
  public:
    void *data;
    unsigned unk4;
    unsigned unk8;
    void FUN_009229C0(unsigned);
};
// Resizes the allocated array according to its capacity flags.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory

// Resizes the allocation according to the flags in its capacity field.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
typedef struct
{
    void *data;
    unsigned unk4;
    unsigned flags;
    void FUN_00922B30(unsigned size);
} ArrayData;
// Adjusts the capacity and storage for 48-byte elements.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct GArrayData
{
    void *data;
    unsigned unk4;
    unsigned unk8;
    void FUN_00922BC0(unsigned count);
};
// Resizes the allocation of 36-byte elements subject to its capacity flags.

typedef struct
{
    void *unk0;
    bool(__thiscall *test)(void *);
} InterfaceVtable;
typedef struct
{
    InterfaceVtable *vtable;
} Interface;
typedef struct
{
    void *unk0;
    void(__thiscall *invoke)(void *, int, int, int *);
} HandlerVtable;
typedef struct
{
    HandlerVtable *vtable;
} Handler;
typedef struct
{
    void *unk[35];
    Handler *(__thiscall *get)(void *);
} ObjectVtable;
typedef struct
{
    ObjectVtable *vtable;
    int unk4[3];
    Interface iface;
} Object;
// Checks an interface and dispatches event 0x21 through its handler.

struct Word
{
    unsigned char a, b, c, d;
};
struct FUN_00922FC0_Object
{
    int pad00;
    Word value;
    int pad08;
    unsigned flags;
    Word FUN_00922FC0();
};
// Returns the stored word if flag 0x10 is set, otherwise zero.

struct Color
{
    unsigned char r, g, b, a;
};
struct FUN_00923000_Object
{
    int unk0;
    int unk4;
    Color unk8;
    unsigned flags;
    Color *FUN_00923000(Color *out);
};
// Copies the stored color when enabled, or a zero color otherwise.

// From src/ThirdParty_Scaleform/0x00922390_FUN_00922390.cpp
// FUNCTION: 0x00922390
void *__fastcall FUN_00922390(Data *p)
{
    while (!p->value)
    {
        Data *parent = p->parent;
        if (!parent || parent->vtable[2](&parent->vtable) != 13)
            return 0;
        p = parent;
    }
    return p->value;
}

// From src/ThirdParty_Scaleform/0x009229C0_FUN_009229C0.cpp
// FUNCTION: 0x009229C0
void GFxArrayData::FUN_009229C0(unsigned n)
{
    unsigned mode = unk8 >> 30;
    if (mode)
    {
        if ((unsigned char)(mode >> 1) & 1)
        {
            if (n < (unk8 & 0x3fffffff))
                return;
        }
        if ((mode & 1) && !n)
            return;
    }
    unk8 = (unk8 & 0xc0000000) | n;
    if (!n)
    {
        if (data)
            GMemory::Free(data);
        data = 0;
        return;
    }
    if (data)
    {
        data = GMemory::Realloc(data, n << 4);
        return;
    }
    unsigned bytes = n << 4;
    data = GMemory::Alloc(bytes);
    memset(data, 0, bytes);
}

// From src/ThirdParty_Scaleform/0x00922A50_FUN_00922A50.cpp
// FUNCTION: 0x00922A50
void __fastcall FUN_00922A50(unsigned *self, void *, unsigned count)
{
    unsigned value = self[2];
    unsigned flags = value >> 30;
    if (flags)
    {
        if (((unsigned char)(flags >> 1)) & 1)
        {
            if (count < (value & 0x3fffffff))
                return;
        }
        if ((flags & 1) && !count)
            return;
    }
    self[2] = (value & 0xc0000000) | count;
    if (!count)
    {
        if (*(void **)self)
            GMemory::Free(*(void **)self);
        *(void **)self = 0;
    }
    else if (*(void **)self)
    {
        *(void **)self = GMemory::Realloc(*(void **)self, count * 20);
    }
    else
    {
        unsigned size = count * 20;
        *(void **)self = GMemory::Alloc(size);
        memset(*(void **)self, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00922B30_FUN_00922B30.cpp
// FUNCTION: 0x00922B30
void ArrayData::FUN_00922B30(unsigned size)
{
    unsigned v = flags;
    unsigned mode = v >> 30;
    if (mode && (((unsigned char)(mode >> 1) & 1) && size < (v & 0x3fffffff) || (mode & 1) && !size))
        return;
    flags = (v & 0xc0000000) | size;
    if (!size)
    {
        if (data)
            GMemory::Free(data);
        data = 0;
    }
    else if (data)
        data = GMemory::Realloc(data, size * 48);
    else
    {
        unsigned bytes = size * 48;
        data = GMemory::Alloc(bytes);
        memset(data, 0, bytes);
    }
}

// From src/ThirdParty_Scaleform/0x00922BC0_FUN_00922BC0.cpp
// FUNCTION: 0x00922BC0
void GArrayData::FUN_00922BC0(unsigned count)
{
    unsigned flags = unk8 >> 30;
    if (flags && (((unsigned char)(flags >> 1) & 1) && count < (unk8 & 0x3fffffff) || (flags & 1) && !count))
        return;
    unk8 = (unk8 & 0xc0000000) | count;
    if (!count)
    {
        if (data)
            GMemory::Free(data);
        data = 0;
    }
    else if (data)
    {
        data = GMemory::Realloc(data, count * 36);
    }
    else
    {
        unsigned size = count * 36;
        data = GMemory::Alloc(size);
        memset(data, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00922C50_FUN_00922C50.cpp
// FUNCTION: 0x00922C50
void FUN_00922C50(Interface *iface, int arg, int value)
{
    Object *obj = iface ? (Object *)((char *)iface - 16) : 0;
    Interface *p = &obj->iface;
    Object *obj2 = p ? (Object *)((char *)p - 16) : 0;
    if (obj2->iface.vtable->test(&obj2->iface))
    {
        Handler *handler = obj->vtable->get(obj);
        if (handler)
            handler->vtable->invoke(handler, 0x21, arg, &value);
    }
}

// From src/ThirdParty_Scaleform/0x00922FC0_FUN_00922FC0.cpp
// FUNCTION: 0x00922FC0
Word FUN_00922FC0_Object::FUN_00922FC0()
{
    volatile Word zero;
    Word *p;
    if (flags & 0x10)
        p = &value;
    else
    {
        zero.c = 0;
        zero.b = 0;
        zero.a = 0;
        zero.d = 0;
        p = (Word *)&zero;
    }
    return *p;
}

// From src/ThirdParty_Scaleform/0x00923000_FUN_00923000.cpp
// FUNCTION: 0x00923000
Color *FUN_00923000_Object::FUN_00923000(Color *out)
{
    Color zero;
    Color *source;
    if (flags & 0x20)
        source = &unk8;
    else
    {
        zero.b = 0;
        zero.g = 0;
        zero.r = 0;
        zero.a = 0;
        source = &zero;
    }
    *out = *source;
    return out;
}
