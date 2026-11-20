struct EntryObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(int);
};
struct Entry { int unk0; EntryObject* unk4; };
struct Collection { Entry* unk0; int unk4; void FUN_009DB020(int); };
// Visits eligible entries in reverse order, accounting for removals.
// FUNCTION: 0x009DB020
void Collection::FUN_009DB020(int arg) {
    int i = unk4;
    while (--i >= 0) {
        EntryObject* obj = unk0[i].unk4;
        if (obj->v3()) {
            obj->v33(arg);
            if (i >= unk4) i = unk4;
        }
    }
}
