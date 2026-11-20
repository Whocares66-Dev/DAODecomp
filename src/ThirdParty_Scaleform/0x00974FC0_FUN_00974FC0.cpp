struct Info { unsigned flags; int b, c, d; };

struct Obj {
    virtual void v0();
    virtual void GetInfo(Info* out);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
    virtual void v31(int* p);
};

struct Holder {
    Obj* obj;
    int unk4, unk8, unkC, unk10;
    bool flag;
    void Release();
    void Set(Obj* o);
};

// Replaces the held object; if it reports flags 0x60000, notifies it through slot 0x7c.
// FUNCTION: 0x00974FC0
void Holder::Set(Obj* o)
{
    if (obj != o) {
        if (obj)
            Release();
        obj = o;
        flag = false;
        Info info;
        o->GetInfo(&info);
        if (info.flags & 0x60000) {
            flag = true;
            obj->v31(&unkC);
        }
    }
}
