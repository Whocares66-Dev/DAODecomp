struct FeslContext;
struct FeslListener
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Notify(void *, FeslContext *);
};
struct FeslContext
{
    char pad0[0x33c0];
    FeslListener *listener;
};
struct FeslConnection
{
    char pad0[0xe0];
    FeslContext *context;
    void FUN_00428940();
};
struct FeslObject
{
    char pad0[0x2c];
    int unk2C;
    char pad30[0x44];
    int unk74;
    char pad78[8];
    FeslConnection *connection;
};
struct FeslWrapper
{
    int unk0;
    FeslObject *object;
};

struct FeslTarget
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
    virtual void Forward(int arg);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_00432530(int arg);
};

typedef void(__thiscall *Callback)(void *);
struct List
{
    int values[16];
    void FUN_00433210(Callback);
};
void __fastcall FUN_0041E430(char *);
void __fastcall FUN_00432060(void *);
void __fastcall FUN_00437B60(void *);
namespace DirtySDK
{
int NetConnDisconnect();
}
struct Context
{
    void FUN_0041F620();
};
struct V1
{
    void *slots[14];
    Context *(__thiscall *get)(void *);
};
struct V2
{
    void *slots[39];
    void(__thiscall *f)(void *);
};
struct V3
{
    void *slot0;
    void(__thiscall *f)(void *, int, void *);
};
struct V4
{
    void *slots[10];
    void(__thiscall *f)(void *);
};
struct Global1
{
    V1 *v;
};
struct Global2
{
    V2 *v;
    char pad[0x44];
    List list;
};
extern Global1 *DAT_00C1DA08;
extern Global2 *DAT_00C1DA20;
namespace Fesl
{
struct Debug
{
    V4 *v;
    static Debug *GetInstance();
};
} // namespace Fesl
struct Data
{
    virtual void slot0();
    virtual void f(int, void *);
    char pad4[0x2c];
    List list;
    List *unk70;
    int unk74;
    int unk78;
    int unk7c;
    char *unk80;
    char pad84[0x80];
    char unk104;
    char pad105[0x1f];
    int unk124;
    char unk128;
    char pad129[0x8b];
    char unk1b4;
    void FUN_00432700(int, int);
};
struct State
{
    int unk0;
    Data *data;
    char pad8[0xc];
    int unk14;
    int unk18;
    int unk1c;
    char unk20;
    char pad21[3];
    char unk24;
};
struct Result
{
    int type;
    char value;
};

// From src/ThirdParty_Fesl/0x00431CE0_FUN_00431CE0.cpp
// Sets the object's state and notifies its listener before updating the
// connection.
// FUNCTION: 0x00431CE0
void __fastcall FUN_00431CE0(FeslWrapper *self, void *, int unused)
{
    self->object->unk74 = 2;
    FeslObject *object = self->object;
    void *value = object ? &object->unk2C : 0;
    FeslContext *context = self->object->connection->context;
    context->listener->Notify(value, context);
    self->object->connection->FUN_00428940();
}

// From src/ThirdParty_Fesl/0x00432530_FUN_00432530.cpp
// Forwards an argument to the target's virtual slot 10 when the inner object
// exists.
// FUNCTION: 0x00432530
void FeslHolder::FUN_00432530(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

// From src/ThirdParty_Fesl/0x004335D0_FUN_004335D0.cpp
// Completes a pending disconnection and reports its result.
// FUNCTION: 0x004335D0
void __fastcall FUN_004335D0(State *self)
{
    if (self->unk24 && self->data->unk124 <= 0)
    {
        DAT_00C1DA20->list.FUN_00433210((Callback)FUN_00432060);
        if (self->data->unk74 || self->data->unk78)
        {
            DAT_00C1DA20->v->f(DAT_00C1DA20);
            FUN_0041E430(self->data->unk80);
            self->data->unk74 = 0;
            self->data->unk78 = 0;
        }
        if (!self->data->unk1b4)
            DirtySDK::NetConnDisconnect();
        DAT_00C1DA08->v->get(DAT_00C1DA08)->FUN_0041F620();
        if (!self->unk1c)
        {
            if (!self->unk14)
            {
                List *p = self->data->unk70;
                if (!p)
                    p = &self->data->list;
                p->FUN_00433210((Callback)FUN_00437B60);
            }
            else
                self->data->FUN_00432700(self->unk14, self->unk18);
        }
        self->data->unk104 = 0;
        self->data->unk128 = 0;
        Fesl::Debug *d = Fesl::Debug::GetInstance();
        d->v->f(d);
        self->unk24 = 0;
        if (self->unk1c == 2)
            self->data->f(2, 0);
        else if (self->unk1c == 1)
        {
            Result r;
            r.value = self->unk20;
            r.type = 8;
            self->data->f(1, &r);
        }
    }
}
