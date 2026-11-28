#include <string.h>
#include "Physics/ISimulatable.h" // verified class header (tools/adopt.py)
#include "Fesl/Allocator.h"

void operator delete(void *) throw();
typedef int(__thiscall *CountFn)(void *);
typedef void *(__thiscall *AtFn)(void *, int);
typedef void(__thiscall *InvokeFn)(void *);
typedef const char *(__thiscall *StringMethod)(void *);

extern char DAT_00ADFF52[];
struct Stub
{
    char pad[12];
    char *text;
    unsigned GetDword_0x20();
    bool FUN_0041FDE0(const char *, void *, int);
};
struct FeslInner
{
    char pad[0x92c];
    char *unk92C;
    void *FUN_004326A0(int);
};
struct FeslCallbackList
{
    int unk0;
    void FUN_00438090(void (*)(), int);
    void FUN_004380E0(void (*)(), int, int, int);
};
struct FeslContext
{
    char pad[0x30];
    FeslCallbackList unk30;
    char pad34[0x3c];
    FeslCallbackList *unk70;
    char pad74[8];
    FeslInner *unk7C;
    char pad80[0x84];
    char unk104[32];
    __forceinline FeslCallbackList *GetCallbacks()
    {
        return unk70 ? unk70 : &unk30;
    }
};
struct FeslHandler
{
    char pad[4];
    FeslContext *unk4;
    char pad8[0x4b4];
    int unk4BC;
};
void FUN_00432040();
void FUN_00431FE0();
void FUN_00437BA0();
int FUN_0041E7E0(int, int, int);
// Handles a Fesl response and dispatches the corresponding callback.

struct Fields
{
    int a, b;
};
struct Pair
{
    char *name;
    int error;
};
struct Context
{
    char pad0[0x30];
    int fallback[16];
    int *target;
    char pad74[8];
    struct Info
    {
        char pad[12];
        int value;
    } *info;
};
struct Object
{
    int unk0;
    Context *context;
    char pad8[16];
    bool flag;
};
bool __fastcall FUN_00421970(Fields *, void *, char *, int *, int);
void FUN_00431FC0();
void FUN_00432020();
void __fastcall FUN_00438090(int *, int, void (*)(), int);
void __fastcall FUN_004380E0(int *, void *, void (*)(), int, int, Pair *);
int FUN_0041E7E0(int, int, int);
// Parses response fields and dispatches the result.

struct Event
{
    int text[256];
    int name[16];
};
struct Listener
{
    void FUN_00442700(Event *);
};
struct List
{
    int unk0;
    Listener **first;
    Listener **last;
    char padC[0x2c];
    Listener *single;
    int depth;
};
struct Data
{
    char pad0[0x46c];
    char text[1024];
    char name[64];
};
struct Manager
{
    virtual void v0();
    virtual void v1(int, int);
    char pad4[0x2c];
    List list;
    List *alternate;
    int state;
    int unk78;
    Data *data;
    void FUN_00433B10(int, int, int, char *);
};
struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int);
    virtual int v9();
    virtual void v10();
    virtual int v11();
};
struct Collection
{
    int unk0;
    Item **items;
    unsigned FUN_00433250();
};
struct Global
{
    char pad[0x48];
    Collection collection;
};
extern Global *DAT_00C1DA20;
struct Service
{
    virtual void v0();
    virtual void v1();
    virtual int v2();
};
Service *FUN_0041E850();
struct FUN_00434B90_Class
{
    int unk0;
    Manager *manager;
    void FUN_00434B90();
};
// Processes connection states and notifies listeners.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct FUN_00435840_Class;
typedef void (FUN_00435840_Class::*Callback)();
struct FUN_00433700_Class
{
    void FUN_00433700(FeslFields *, FUN_00435840_Class *, Callback, int, int);
};
struct FeslManager;
struct FeslRequest
{
    virtual FUN_00433700_Class *Create();
};
struct FeslService
{
    virtual void f0();
    virtual FeslRequest *Request();
    char pad[0x68];
    void *unk6c;
};
struct FeslManager
{
    char pad[0x80];
    FeslService *unk80;
};
struct FUN_00435840_Class
{
    int unk00;
    FeslManager *unk04;
    char pad08[12];
    int unk14;
    char pad18[8];
    char unk20[64];
    void FUN_00435840(char *);
    void FUN_00434950();
};
// Creates a request using the supplied string when none is pending.

// Stand-in: the object's +8 sub-object, whose method FUN_00440390 takes one
// stack argument.
class FeslSubObject
{
  public:
    void FUN_00440390(int p);
};

// Stand-in object: its first 8 bytes are unknown; the sub-object sits at +8.
class FeslObject
{
  public:
    int pad0[2];
    FeslSubObject sub;
    void FUN_00436290(int p);
};

namespace Fesl
{
struct FeslDate
{
    int unk4, unk8, unkC;
    FeslDate();
};
} // namespace Fesl
struct Thing
{
    int pad0[3];
    Thing *atC;
    int pad1[(0x148 - 0x10) / 4];
    Fesl::FeslDate date;
    int tail[(0x340 - 0x154) / 4];
    Thing();
    void FUN_00436800(int);
    void FUN_004314F0(const Thing &);
    void FUN_004362D0();
};

struct FeslBuffer
{
    int unk0;
    unsigned char *unk4;
    int pad8[256];
    unsigned unk408;
    int unk40C;
    unsigned unk410;
    int unk414;
};
struct FeslReader
{
    int unk0;
    FeslBuffer *unk4;
};
__forceinline void ReadValue(FeslBuffer *b, __int64 &value)
{
    if (*(volatile unsigned *)&b->unk410 + 4 > b->unk408)
    {
        b->unk414 = -1004;
        return;
    }
    unsigned char *data = b->unk4;
    if (b->unk414 == 0)
    {
        value = (__int64)data[b->unk410++] << 24;
        value |= (__int64)data[b->unk410++] << 16;
        value |= (__int64)data[b->unk410++] << 8;
        value |= data[b->unk410++];
    }
}
// Reads a big-endian four-byte value from the buffer.

struct FeslStream
{
    virtual void vf0();
    virtual void seek(__int64, int);
    virtual void write(const void *, int);
    int pad[257];
    unsigned unk408, unk40C, unk410;
    int unk414;
};
struct FeslWrapper
{
    int unk0;
    FeslStream *unk4;
    void FUN_00436D30(const void *, int);
};
// Writes data at a displaced stream position and restores the saved offsets.

namespace Fesl
{
struct FeslDateTime
{
    int data[3];
    FeslDateTime();
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
struct Source
{
    int a, b, c, d;
    char name[32];
    char other[32];
    Fesl::FeslDateTime first, second;
    int value;
};
struct Dest
{
    int a, b, c, d;
    Fesl::FeslDateTime first, second;
    int value;
    char other[32], name[32];
    Dest *FUN_004373D0(const Source *src);
};
__forceinline void copyText(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}
// Initializes fields and copies dates and strings from the source.

// From src/ThirdParty_Fesl/0x00434530_FUN_00434530.cpp
// FUNCTION: 0x00434530
void __fastcall FUN_00434530(FeslHandler *self, void *, Stub *response, int unused)
{
    if (response->GetDword_0x20() == 0)
    {
        struct
        {
            Stub *volatile saved;
            int data[8];
        } buffer;
        buffer.saved = response;
        char *version = (char *)buffer.data;
        if (!response->FUN_0041FDE0("version", version, 32))
            version[0] = 0;
        int len = strlen(buffer.saved->text);
        void *p = self->unk4->unk7C->FUN_004326A0(len);
        if (p)
            buffer.saved->FUN_0041FDE0("tos", p, len);
        FeslContext *contextCopy = self->unk4;
        char *__restrict destination = contextCopy->unk104;
        strncpy(destination, version, 32);
        FeslContext *context = self->unk4;
        FeslInner *__restrict inner = context->unk7C;
        char *s = inner->unk92C;
        if (!s)
            s = DAT_00ADFF52;
        FeslCallbackList *cb = context->GetCallbacks();
        cb->FUN_00438090(FUN_00432040, (int)s);
    }
    else
        switch (self->unk4BC)
        {
        case 0: {
            FeslContext *context = self->unk4;
            unsigned code = response->GetDword_0x20();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            FeslCallbackList *cb = context->GetCallbacks();
            cb->FUN_004380E0(FUN_00437BA0, code, 0, 0);
        }
        break;
        case 1: {
            FeslContext *context = self->unk4;
            unsigned code = response->GetDword_0x20();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            FeslCallbackList *cb = context->GetCallbacks();
            cb->FUN_00438090(FUN_00431FE0, code);
        }
        break;
        }
}

// From src/ThirdParty_Fesl/0x004346A0_FUN_004346A0.cpp
// FUNCTION: 0x004346A0
int __fastcall FUN_004346A0(Object *self, void *, int input)
{
    bool dispatch;
    struct
    {
        int error;
        int result;
    } status;
    Fields fields;
    fields.b = 0;
    fields.a = input;
    int count = 0;
    status.error = 0;
    dispatch = true;
    status.result = 0x15;
    struct Storage
    {
        int names[32];
        char *allocated[32];
        Pair pairs[32];
    } storage;
    char *names = (char *)storage.names;
    self->flag = false;
    while (((bool(__thiscall *)(Fields *, char *, int *, int))FUN_00421970)(&fields, names, &status.error, 128))
    {
        if (!_stricmp(names, "parentalEmail"))
            self->flag = true;
        else if (!_stricmp(names, "dob"))
        {
            if (status.error == 15)
            {
                self->flag = true;
                dispatch = false;
                break;
            }
            if (status.error == 16)
            {
                status.result = -165;
                dispatch = false;
                break;
            }
        }
        int len = strlen(names) + 1;
        char *p = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(len, 2);
        storage.allocated[count] = p;
        char *src = names;
        char *dst = p;
        char ch;
        do
        {
            ch = *src++;
            *dst++ = ch;
        } while (ch);
        storage.pairs[count].name = p;
        storage.pairs[count].error = status.error;
        if (++count >= 32)
            break;
    }
    if (self->flag)
    {
        Context *c = self->context;
        int value = c->info->value;
        ((void(__thiscall *)(int *, void (*)(), int))FUN_00438090)(c->target ? c->target : c->fallback, FUN_00431FC0,
                                                                   value);
    }
    if (dispatch)
    {
        int result = status.result;
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        Context *c = self->context;
        ((void(__thiscall *)(int *, void (*)(), int, int, Pair *))FUN_004380E0)(
            c->target ? c->target : c->fallback, FUN_00432020, result, count, storage.pairs);
    }
    for (int i = 0; i < count; i++)
        Fesl::Allocator::GetInstance()->vf08_Free(storage.allocated[i], 2);
    return status.result;
}

// From src/ThirdParty_Fesl/0x00434B90_FUN_00434B90.cpp
// FUNCTION: 0x00434B90
void FUN_00434B90_Class::FUN_00434B90()
{
    bool ok = true;
    Collection *c = &DAT_00C1DA20->collection;
    unsigned i = 0;
    while (ok && i < c->FUN_00433250())
    {
        Item *item = c->items[i];
        int state = item->v9();
        if (state == 5)
        {
            Manager *m = manager;
            int x = item->v11();
            m->FUN_00433B10(x, 2, 5, "");
            return;
        }
        ok = state == 3 || state == 4;
        if (!ok)
            item->v8(FUN_0041E850()->v2());
        ++i;
    }
    if (!ok)
        return;
    manager->state = 5;
    manager->v1(17, 0);
    char *src = manager->data->text;
    if (*src)
    {
        Event e;
        char *name = manager->data->name;
        strncpy((char *)e.text, src, 1024);
        if (name)
            strncpy((char *)e.name, name, 64);
        else
            ((char *)e.name)[0] = 0;
        Manager *m = manager;
        List *l;
        if (m->alternate)
            l = m->alternate;
        else
            l = &m->list;
        Listener **p = l->first;
        Listener **end = l->last;
        ++l->depth;
        for (; p != end; ++p)
            if (*p)
                (*p)->FUN_00442700(&e);
        if (l->single)
            l->single->FUN_00442700(&e);
        --l->depth;
    }
    else
    {
        List *l = manager->alternate;
        if (!l)
            l = &manager->list;
        Listener **p = l->first;
        Listener **end = l->last;
        ++l->depth;
        for (; p != end; ++p)
            if (*p)
                (*p)->FUN_00442700(0);
        if (l->single)
            l->single->FUN_00442700(0);
        --l->depth;
    }
}

// From src/ThirdParty_Fesl/0x00435840_FUN_00435840.cpp
// FUNCTION: 0x00435840
void FUN_00435840_Class::FUN_00435840(char *text)
{
    if (!unk14)
    {
        char *dest = unk20;
        if (!text)
            *dest = 0;
        else
            strncpy(dest, text, 64);
        int buffer[64];
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)buffer, 256);
        typedef void(__thiscall * Parse)(void *, FeslFields *, char *);
        void *parser = unk04->unk80->unk6c;
        (*(Parse **)parser)[19](parser, &fields, text);
        Callback cb = &FUN_00435840_Class::FUN_00434950;
        int zero = 0;
        FeslRequest *req = unk04->unk80->Request();
        req->Create()->FUN_00433700(&fields, this, cb, zero, 10000);
        unk14 = fields.data[9];
        fields.FUN_004244C0();
    }
}

// From src/ThirdParty_Fesl/0x00436290_FUN_00436290.cpp
// FUNCTION: 0x00436290
void FeslObject::FUN_00436290(int p)
{
    if (p != 0)
        sub.FUN_00440390(p);
}

// From src/ThirdParty_Fesl/0x00436800_FUN_00436800.cpp
// FUNCTION: 0x00436800
void Thing::FUN_00436800(int)
{
    Thing *target = *(Thing **)(*(int *)((char *)this + 4) + 0x7c);
    target->atC->FUN_004314F0(Thing());
    FUN_004362D0();
}

// From src/ThirdParty_Fesl/0x00436B80_FUN_00436B80.cpp
// FUNCTION: 0x00436B80
void __fastcall FUN_00436B80(FeslReader *self, void *, unsigned *out)
{
    __int64 value = 0;
    ReadValue(self->unk4, value);
    *out = (unsigned)value;
}

// From src/ThirdParty_Fesl/0x00436D30_FUN_00436D30.cpp
// FUNCTION: 0x00436D30
void FeslWrapper::FUN_00436D30(const void *data, int size)
{
    unsigned a = unk4->unk408;
    unsigned b = unk4->unk410;
    if (size < 0)
        unk4->seek((unsigned)(size + 0x80000000u), 4);
    else
        unk4->seek((__int64)size + 0x80000000i64, 4);
    unk4->write(data, size);
    if (unk4->unk414)
    {
        if (b > unk4->unk40C)
            unk4->unk414 = -1002;
        else
            unk4->unk410 = b;
        if (a > unk4->unk40C)
            unk4->unk414 = -1002;
        else
            unk4->unk408 = a;
    }
}

// From src/ThirdParty_Fesl/0x00436F10_FUN_00436F10.cpp
// FUNCTION: 0x00436F10
Physics::ISimulatable *Physics::ISimulatable::DeletingDestructor(unsigned char flags)
{
    this->ISimulatable::~ISimulatable();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00437150_FUN_00437150.cpp
// FUNCTION: 0x00437150
void __fastcall FUN_00437150(void *object)
{
    void *list = (char *)object + 0x24;
    for (int i = 0; i < ((CountFn)(*(void ***)list)[1])(list); ++i)
    {
        void *item = ((AtFn)(*(void ***)list)[3])(list, i);
        ((InvokeFn)(*(void ***)item)[11])(item);
    }
}

// From src/ThirdParty_Fesl/0x004373A0_FUN_004373A0.cpp
// FUNCTION: 0x004373A0
int FUN_004373A0(void *a, void *b)
{
    return _stricmp((*(StringMethod **)a)[1](a), (*(StringMethod **)b)[1](b));
}

// From src/ThirdParty_Fesl/0x004373D0_FUN_004373D0.cpp
// FUNCTION: 0x004373D0
Dest *Dest::FUN_004373D0(const Source *src)
{
    Dest *self = this;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->first.FeslDateTime::FeslDateTime();
    self->second.FeslDateTime::FeslDateTime();
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    self->d = src->d;
    copyText(self->name, src->name);
    self->first = src->first;
    copyText(self->other, src->other);
    self->value = src->value;
    self->second = src->second;
    return self;
}
