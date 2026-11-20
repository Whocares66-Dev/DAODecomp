#pragma pack(push, 4)
struct Val { unsigned char type; double num; int extra; void Destroy(); };
#pragma pack(pop)

struct Out { unsigned char type; Out() {} };

struct Target {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Set(void* env, void* obj, Val* v, Out* o);
};

struct Env { char pad[0x78]; char* p; };

struct Holder {
    int unk0, unk4, unk8, unkC;
    Target t;
    void Run(Env* env, double* d);
};

// FUNCTION: 0x009C67D0
void Holder::Run(Env* env, double* d)
{
    Val v; Out o;
    char** q = &env->p;
    v.num = *d;
    v.type = 3;
    o.type = 0;
    t.Set(q, *q + 0x1d8, &v, &o);
    if (v.type >= 5) v.Destroy();
    v.num = d[1];
    v.type = 3;
    o.type = 0;
    t.Set(q, *q + 0x1dc, &v, &o);
    if (v.type >= 5) v.Destroy();
}
