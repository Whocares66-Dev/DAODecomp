struct RCPtr { int* p; void Assign(const RCPtr& other); };

struct ObjNode;
struct ObjOps {
    void (__fastcall *addRef)(ObjNode* n);
    void (__fastcall *release)(ObjNode* n, int flag);
};
struct ObjNode { int unk0; int unk4; ObjOps* ops; };

struct Rec {
    ObjNode* node;
    RCPtr a;
    RCPtr b;
    int c, d, e, f, g;
    char h;
    Rec* Assign(const Rec& o);
};

// Assignment operator: copies a node handle (add-ref'd via its ops table) plus two ref-counted pointers and plain fields.
// FUNCTION: 0x00986C60
Rec* Rec::Assign(const Rec& o)
{
    if (o.node) o.node->ops->addRef(o.node);
    if (node) node->ops->release(node, 0);
    node = o.node;
    a.Assign(o.a);
    b.Assign(o.b);
    c = o.c;
    d = o.d;
    e = o.e;
    f = o.f;
    g = o.g;
    h = o.h;
    return this;
}
