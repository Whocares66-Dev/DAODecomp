// Candidate for 0x0099B690 FUN_0099B690. Check: python tools/daocheck.py <this file>

// Stand-ins: refcounted object (refcount at +0xc), a 2-byte sub-object, and the holder with a pointer and a sub-object.
struct RefObj {
    char pad0[0xc];
    int refCount;
    void Release();
};

struct RefPtr {
    RefObj* p;
};

struct Sub {
    unsigned char b0;
    unsigned char b1;
    void Assign(Sub* v);
};

struct Src {
    RefPtr* ptr;
    Sub* sub;
};

struct Holder {
    RefObj* ptr;
    Sub sub;
    // Takes a new reference from src, releases the old one, then copies the sub-object.
    void Set(const Src& src);
};

// FUNCTION: 0x0099B690
void Holder::Set(const Src& src) {
    RefObj* n = src.ptr->p;
    n->refCount++;
    RefObj* old = ptr;
    if (--old->refCount == 0) {
        old->Release();
    }
    ptr = n;
    Sub* v = src.sub;
    Sub* d = &sub;
    d->Assign(v);
    d->b1 = v->b1;
}
