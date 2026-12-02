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
struct FeslDate
{
    void FeslDate_Constructor_or_Destructor();
};
struct Fesl43C8FeslDateTime
{
    int *v;
    Elem *first;
    Elem *last;
    Elem *cap;
    FeslAlloc alloc;
    int pad[0x12];
    int value;
    int pad60[5];
    char valid;
    __forceinline void cleanup()
    {
        *(int **)((char *)this + 0x68) = &DAT_00AE8840;
        v = &DAT_00AE56F8;
        ((FeslRange *)&first)->FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (cap - first) * 32);
    }
    Fesl43C8FeslDateTime *FUN_0043C3A0(const Fesl43C8FeslDateTime &);
    void FeslDate_Constructor_or_Destructor();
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

// From src/ThirdParty_Fesl/0x0043F2E0_FUN_0043F2E0.cpp
// Starts a Fesl request or reports its failure.
// FUNCTION: 0x0043F2E0
void FUN_0043E110_Class::FUN_0043F2E0()
{
    FeslLookup *lookup = DAT_00C1D9E4->f3c();
    FeslLookup *p = (FeslLookup *)lookup->FUN_00439C00(key);
    Fesl::Fesl43C8FeslDateTime *q = (Fesl::Fesl43C8FeslDateTime *)p;
    if (p)
        q = (Fesl::Fesl43C8FeslDateTime *)p->FUN_00439AD0(key2);
    Fesl::Fesl43C8FeslDateTime data;
    data.FUN_0043C3A0(*q);
    if (FUN_0041E260() && (FUN_0041E260()->f8() == 5 || FUN_0041E260()->f8() == 4))
    {
        if (FUN_00436F30((char *)this) && data.valid)
        {
            int err = FUN_0043E0C0((FeslData *)&data);
            if (err)
            {
                Fesl43C8Class *s = DAT_00C1D9E4->f60()->f0();
                FeslLookup *l = DAT_00C1D9E4->f3c();
                s->FUN_00438420(l->FUN_00437650(err), this, &FUN_0043E110_Class::FUN_0043E110, 0);
                ((Fesl::FeslDate *)&data)->FeslDate_Constructor_or_Destructor();
                return;
            }
        }
        struct
        {
            int words[64];
        } buffer;
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)&buffer, 256);
        char *keyptr = key2;
        FeslLookup *a = DAT_00C1D9E4->f3c();
        Service *b = DAT_00C1D9E4->f60();
        typedef void(__thiscall * Send)(Service *, void *, char *, char **, int, int);
        Send *send = ((Send *)*(void **)b) + 10;
        (*send)(b, &fields, key3, &keyptr, 1, a->f68());
        Fesl43C8Class *dispatcher = DAT_00C1D9E4->f60()->f0();
        dispatcher->f8(&fields, Fesl43C8Callback(this, &FUN_0043E110_Class::FUN_0043E110), 0, 10000);
        fields.Init();
    }
    else if (data.valid)
    {
        int err = FUN_0043E0C0((FeslData *)&data);
        if (err || data.value == -1)
        {
            FeslLookup *l = DAT_00C1D9E4->f3c();
            int status = l->FUN_00437650(err);
            FeslLookup *l2 = DAT_00C1D9E4->f3c();
            l2->container.FUN_00437E20(FUN_00437B70, this, status);
            ((Fesl::FeslDate *)&data)->FeslDate_Constructor_or_Destructor();
            return;
        }
    }
    else
    {
        FeslLookup *l = DAT_00C1D9E4->f3c();
        int status = l->FUN_00437650(-707);
        FeslLookup *l2 = DAT_00C1D9E4->f3c();
        l2->container.FUN_00437E20(FUN_00437B70, this, status);
    }
    data.cleanup();
}
