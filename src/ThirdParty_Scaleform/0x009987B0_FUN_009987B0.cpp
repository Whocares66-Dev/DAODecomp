class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

struct Obj;
struct ObjOps {
    int unk0;
    void (__fastcall *Release)(Obj* self, int flag) throw();
};
struct Obj {
    int unk0;
    int unk4;
    ObjOps* ops;
};

struct ObjPtr {
    Obj* p;
    ~ObjPtr() throw() { if (p) p->ops->Release(p, 0); }
};

class GFxTextEditorKit : public GRefCountBaseImpl {
public:
    ObjPtr p10;
    ObjPtr p14;
    ObjPtr p18;
    ObjPtr p1C;
    virtual ~GFxTextEditorKit() throw();
};

// Destroys the four held objects, then the base.
// FUNCTION: 0x009987B0
GFxTextEditorKit::~GFxTextEditorKit() throw()
{
}
