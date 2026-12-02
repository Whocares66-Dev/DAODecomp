
typedef void(__thiscall *Callback0)(void *);
typedef void(__fastcall *Callback1)(void *, int);

struct Entry
{
    void FUN_00983A20(int *);
    void FUN_00983360();
};
struct State
{
    int unk0;
    char *unk4;
    int unk8[4];
    int *unk18;
    char *FUN_00983430(unsigned);
};
double __cdecl _CIasin();

struct GFxRes
{
    char pad[0xE4];
    bool flag;
};

struct GFxProvider
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual GFxRes *GetRes();
};

struct GFxHolder
{
    char pad[0x74];
    GFxProvider *provider;
    bool GetFlag();
};

struct MemberVisitor
{
    // Empty: the deleting destructor 0x00932020 only restores the base vftable.
    virtual ~MemberVisitor()
    {
    }
    int unk4;
    int unk8;
    unsigned char unkC;
    unsigned char unkD;
    MemberVisitor(int a, int b, unsigned char c, unsigned char d);
};

struct VTable1
{
    void *pad[16];
    void *(__thiscall *method)(void *);
};
struct Object1
{
    VTable1 *vtable;
};
struct VTable2
{
    void *pad[3];
    void *(__thiscall *method)(void *, int);
};
struct Object2
{
    VTable2 *vtable;
};
struct VTable3
{
    void *pad;
    void(__fastcall *method)(void *, int);
};
struct Object3
{
    char pad[8];
    VTable3 *vtable;
};
struct Data1
{
    char pad[0x74];
    Object1 *object;
};
struct Data2
{
    char pad[0x18];
    Data1 *data;
};
void __fastcall FUN_009AF210(Object3 *);
// Obtains an object and invokes its initialization and virtual operation.

struct FUN_00933370_Argument;
struct FUN_00933370_Callbacks
{
    void(__fastcall *unk0)(FUN_00933370_Argument *);
    void(__fastcall *unk4)(FUN_00933370_Argument *, int);
};
struct FUN_00933370_Argument
{
    int unk0, unk4;
    FUN_00933370_Callbacks *unk8;
};
struct FUN_00933370_State
{
    FUN_00933370_Argument *unk0;
    bool unk4;
    int unk8;
};
// Initializes the state and retains the supplied pointer.

// Stand-in: a holder of a pointer at +0 and a flag at +4; returns the pointer
// offset by 0x6c or 0x10 depending on the flag, or null when the pointer is
// null.
struct Holder09333B0
{
    char *ptr;          // +0x00
    unsigned char flag; // +0x04
    char *GetOffset();
};

struct FUN_00933850_Object
{
    char pad0[0xd8];
    int *items;
    int count;
    int FUN_00933850(int index);
};

typedef void(__thiscall *Callback)(void *, int, int, void *);
typedef struct
{
    Callback *vtable;
} Object;
typedef struct
{
    int unk0;
    Object *unk4;
    char unk8;
} Args;
// Invokes the object's callback when the flag and object are present.

// From src/ThirdParty_Scaleform/0x00933150_FUN_00933150.cpp
// FUNCTION: 0x00933150
void FUN_00933150(Data2 *data)
{
    char *p = (char *)data->data->object->vtable->method(data->data->object);
    Object2 *q = (Object2 *)(p + 0x10);
    Object3 *result = (Object3 *)q->vtable->method(q, 0x1a);
    if (result)
    {
        FUN_009AF210(result);
        result->vtable->method(result, 0);
    }
}
