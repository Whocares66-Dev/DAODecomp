struct Node;
struct NodeVt { int pad0; void (__fastcall *release)(Node* self, int zero); };
struct Node { int unk0; int unk4; NodeVt* owner; };
struct Holder {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void Apply(void* a, Node* b);
};
struct Src { void FUN_00939640(Node** out, int n); };
struct Arg { char pad[0x78]; Src* src; };
struct Target { int unk0; int unk4; int unk8; int unkC; Holder h10; void FUN_009B93E0(Arg* arg); };

// Applies the node produced by arg->src to this->h10, then releases it.
// FUNCTION: 0x009B93E0
void Target::FUN_009B93E0(Arg* arg)
{
    Node* n;
    arg->src->FUN_00939640(&n, 5);
    h10.Apply(&arg->src, n);
    if (n)
        n->owner->release(n, 0);
}
