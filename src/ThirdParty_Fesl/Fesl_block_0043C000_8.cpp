// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
namespace Physics
{
struct Fesl43C8MemoryReadStream
{
    const char *vfunction8(const char *);
    void FUN_0041CEC0(void *, int);
};
} // namespace Physics
struct FeslBuffer
{
    char *first;
    char *last;
    char *end;
    Physics::Fesl43C8MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
    void FUN_0043CF10(void *);
};
struct Fesl43C8Record
{
    char pad[16];
    FeslBuffer value;
    char rest[68];
};
Fesl43C8Record *FUN_00438970(Fesl43C8Record *, Fesl43C8Record *, FeslBuffer *, unsigned char);
bool FUN_00438210(const FeslBuffer *, const Fesl43C8Record *);
struct FeslObject
{
    char pad[0xe0];
    Fesl43C8Record *first;
    Fesl43C8Record *last;
    char pad2[8];
    unsigned char flag;
    void FUN_0043D000(void *);
};

struct FeslData;
struct __single_inheritance FUN_0043E110_Class;
struct Fesl43C8Callback;
typedef void (FUN_0043E110_Class::*Method)(int, int);
void FUN_00437B40(Fesl43C8Callback *, int, int);
void FUN_00437B70();
struct MethodBinding
{
    FUN_0043E110_Class *object;
    Method method;
    __forceinline MethodBinding(FUN_0043E110_Class *target, Method member)
    {
        method = member;
        object = target;
    }
};
struct Fesl43C8Callback
{
    void (*invoke)(Fesl43C8Callback *, int, int);
    struct
    {
        FUN_0043E110_Class *object;
        unsigned methodWords[4];
    } storage;
    __forceinline Fesl43C8Callback(FUN_0043E110_Class *target, Method method) : invoke(FUN_00437B40)
    {
        memset(storage.methodWords, 0, sizeof(storage.methodWords));
        MethodBinding binding(target, method);
        memcpy(&storage, &binding, sizeof(binding));
    }
};
struct FeslContainer
{
    void FUN_00437E20(void (*)(), void *, int);
};
struct FeslLookup
{
    int FUN_00437650(int);
    void *FUN_00439C00(const char *);
    void *FUN_00439AD0(const char *);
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
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual int f68();
    char pad[0x9c];
    FeslContainer container;
};
struct Fesl43C8Class
{
    void FUN_00438420(int, FUN_0043E110_Class *, Method, unsigned);
    virtual void f0();
    virtual void f4();
    virtual void f8(void *, const Fesl43C8Callback &, int, int);
};
struct Service
{
    virtual Fesl43C8Class *f0();
    virtual void f4();
    virtual void f8();
    virtual void fc();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28(void *, char *, char **, int, int);
};
struct FeslInterface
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
    virtual FeslLookup *f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual Service *f60();
};
extern FeslInterface *DAT_00C1D9E4;
struct Fesl43C8State
{
    virtual void f0();
    virtual void f4();
    virtual int f8();
};
Fesl43C8State *FUN_0041E260();
bool __fastcall FUN_00436F30(char *);

struct Fesl43C8ClassA
{
    void Init();
};
struct FeslFields : Fesl43C8ClassA
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct Elem
{
    int words[8];
};
struct FeslAlloc
{
    void FUN_0041CEC0(void *, int);
};
struct FeslRange
{
    void FUN_00438ED0(Elem *, Elem *);
};
extern int DAT_00AE56F8, DAT_00AE8840;
namespace Fesl
{
struct Fesl43C8FeslDateTime
{
    int *v;
    Elem *first;
    Elem *last;
    Elem *cap;
    FeslAlloc alloc;
    int pad[0x12];
    int value;
    int pad60[2];
    int *dateVtable;
    int pad6C[2];
    char valid;
    __forceinline void cleanup()
    {
        dateVtable = &DAT_00AE8840;
        v = &DAT_00AE56F8;
        ((FeslRange *)&first)->FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (cap - first) * 32);
    }
    Fesl43C8FeslDateTime *FUN_0043C3A0(const Fesl43C8FeslDateTime &);
    void FUN_00439BC0();
};
} // namespace Fesl
struct __single_inheritance FUN_0043E110_Class
{
    char pad[4];
    char key[32];
    char key2[36];
    char key3[1];
    int FUN_0043E0C0(FeslData *);
    void FUN_0043E110(int, int);
    void FUN_0043F2E0();
};

// From src/ThirdParty_Fesl/0x0043D000_FUN_0043D000.cpp
// Looks up a string key and updates the corresponding record.
// FUNCTION: 0x0043D000
void FeslObject::FUN_0043D000(void *arg)
{
    Physics::Fesl43C8MemoryReadStream alloc;
    const char *name = alloc.vfunction8("EASTL basic_string");
    const char *s = (const char *)arg + 0x18;
    FeslBuffer key;
    key.first = 0;
    key.last = 0;
    key.end = 0;
    key.alloc.vfunction8(name);
    key.FUN_00433270(s, s + strlen(s));
    Fesl43C8Record *last = this->last;
    Fesl43C8Record *found = FUN_00438970(first, last, &key, flag);
    if (found != last && !FUN_00438210(&key, found))
    {
        Fesl43C8Record *end = found;
        ++end;
        const Fesl43C8Record *&endref = (const Fesl43C8Record *&)end;
        if (found != endref)
            last = found;
    }
    if (last != this->last)
        last->value.FUN_0043CF10(arg);
    int n = key.end - key.first;
    if (n > 1 && key.first)
        key.alloc.FUN_0041CEC0(key.first, n);
}
