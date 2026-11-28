struct Sink;
struct SinkVtbl
{
    void *f0;
    void *f1;
    void(__thiscall *f2)(Sink *, int, int);
};
struct Sink
{
    SinkVtbl *vtbl;
};
struct Provider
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
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int v23();
};
struct Holder
{
    char pad[0x24];
    Provider *provider;
};
struct Sub
{
    int FUN_00983120(int a);
};
struct Data
{
    char pad[0x50];
    Sub sub;
    char padx[0xc];
    Sink *sink;
    char flag;
};
struct Req
{
    int unk0;
};
struct GFxLoadQueueEntryMT_LoadCSS
{
    int unk4, unk8;
    Holder *holder;
    Data *data;
    Req *req;
    virtual void e0();
    virtual bool FUN_0094FA50();
};
bool __fastcall FUN_0094FA40(Req *self);

// Checks readiness and forwards the provider value to the sink.
// FUNCTION: 0x0094FA50
bool GFxLoadQueueEntryMT_LoadCSS::FUN_0094FA50()
{
    if (!data->flag)
    {
        if (!FUN_0094FA40(req))
            return false;
        int v = holder->provider->v23();
        Sink *s = data->sink;
        void(__thiscall * *fn)(Sink *, int, int) = &s->vtbl->f2;
        (*fn)(s, v, data->sub.FUN_00983120(v));
    }
    return true;
}
