struct Src;
typedef void (__thiscall *Fn0)(Src*);
typedef void (__fastcall *Fn1)(Src*, int);
struct Vt8 { Fn0 f0; Fn1 f1; };
struct SrcVt {
    int s0;
    const char* (__thiscall *GetName)(Src*);
    int s2, s3;
    int (__thiscall *GetId)(Src*);
};
struct Src {
    SrcVt* vt;
    int unk4;
    Vt8* vt8;
};
struct Info { char pad[0x14]; int id; };

struct StrBuf { char c[4]; void FUN_0090F6E0(const char* s); };
struct Holder {
    int unk0;
    int unk4;
    Info* info;
    int unkC;
    Src* src;
    char flag14;
    char flag15;
    char pad16[2];
    StrBuf str;
    int unk1C, unk20, unk24, unk28, unk2C, unk30;
    void Set(Src* s, int a, Info* i);
};


// FUNCTION: 0x00915BA0
void Holder::Set(Src* s, int a, Info* i)
{
    if (s)
        s->vt8->f0(s);
    if (src)
        src->vt8->f1(src, 0);
    src = s;
    unk4 = a;
    info = i;
    unkC = i ? i->id : 0;
    flag14 = 0;
    flag15 = 0;
    if (s)
        str.FUN_0090F6E0(s->vt->GetName(s));
    else
        str.FUN_0090F6E0("");
    unk24 = 0;
    unk1C = 0;
    unk20 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = s ? s->vt->GetId(s) : 0;
}
