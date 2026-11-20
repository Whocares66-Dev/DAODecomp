struct Object {
    virtual void v0();
    virtual void v1();
    virtual int v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual bool v18();
};
struct State { char flag; void FUN_00983360(); void FUN_00984200(void*); };
struct Args { int unk0; State* unk4; Object* unk8; int unkC[3]; int unk18; };
void FUN_009A42A0(int, Object*, Object*);
// Updates the state based on the attached object's type and status.
// FUNCTION: 0x009BAD10
void FUN_009BAD10(Args* a) {
    if (a->unk8 && a->unk8->v2() == 0x19 && !a->unk8->v18()) {
        Object* p = a->unk8;
        char* base = p ? (char*)p - 0x10 : 0;
        Object* q = base ? (Object*)(base + 0x10) : 0;
        Object* r = base ? (Object*)(base + 0x10) : 0;
        FUN_009A42A0(a->unk18, r, q);
        a->unk4->FUN_00984200(base);
    } else {
        State* s = a->unk4;
        s->FUN_00983360();
        s->flag = 1;
    }
}


