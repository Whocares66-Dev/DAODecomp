struct Ref;
struct RefVtable { void (__fastcall *addRef)(Ref*); };
struct Resource {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual unsigned f38() throw();
};
struct Ref { int pad[2]; RefVtable* vt; int padC; Resource* resource; };
struct Input { int pad[7]; Ref* ref; };
class GFxLoaderTask {
public:
    GFxLoaderTask(int, int) throw();
    virtual ~GFxLoaderTask() throw() {}
    int pad[6];
};
class GFxMovieBindProcess : public GFxLoaderTask {
public:
    GFxMovieBindProcess(int, Input*, int) throw();
    virtual ~GFxMovieBindProcess() throw();
    int unk1C, unk20;
    Ref* volatile unk24;
    Resource* unk28;
    bool unk2C;
    int unk30;
};
// Initializes a binding process from its task and resource.
// FUNCTION: 0x00917B60
GFxMovieBindProcess::GFxMovieBindProcess(int a, Input* b, int c) throw() : GFxLoaderTask(a, 0x20003) {
    unk1C = 0;
    unk20 = 0x90000;
    Ref* ref = b->ref;
    if (ref) ref->vt->addRef(ref);
    unk24 = b->ref;
    unk30 = c;
    unk28 = unk24->resource;
    unk2C = (unk28->f38() >> 4) & 1;
}






