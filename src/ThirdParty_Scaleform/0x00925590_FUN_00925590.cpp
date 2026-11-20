struct Obj;
struct ObjVT {
    void (__fastcall *addRef)(Obj*);
    void (__fastcall *release)(Obj*, int);
};
struct Obj {
    int pad0[2];
    ObjVT* vt;
};
struct Shared {
    int pad0[3];
    int refCount;
    void FUN_009802B0();
    __forceinline void Release() {
        if (--refCount == 0)
            FUN_009802B0();
    }
};
struct Inner {
    int v;
    Obj* obj;
};
struct Src {
    Shared** shared;
    Inner* inner;
};
struct Holder {
    Shared* shared;
    int v;
    Obj* obj;
    void Assign(Src* src);
};

// Copy-assigns from src: shared refcount, a value, and a refcounted object pointer.
// FUNCTION: 0x00925590
void Holder::Assign(Src* src) {
    Shared* s = *src->shared;
    s->refCount++;
    shared->Release();
    shared = s;
    Inner* in = src->inner;
    v = in->v;
    Obj* o = in->obj;
    if (o)
        o->vt->addRef(o);
    if (obj)
        obj->vt->release(obj, 0);
    obj = in->obj;
}
