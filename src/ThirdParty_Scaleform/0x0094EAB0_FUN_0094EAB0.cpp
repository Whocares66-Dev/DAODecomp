struct Holder;
struct Child {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Child* Find(int id);
};
struct Node;
struct NodeTable {
    void* unk0;
    void (__fastcall *fn)(Node*, int);
};
struct Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void Attach(Holder* h);
    int unk4;
    NodeTable* table;
};
struct ScaleformObject {
    void FUN_009B3C00();
};
struct Holder {
    char pad0[0x10];
    Child child;
    char pad1[0x9d0 - 0x14];
    ScaleformObject* obj;
    char pad2[0xae9 - 0x9d4];
    bool flag;
    void FUN_0094EAB0(bool b);
};

// FUNCTION: 0x0094EAB0
void Holder::FUN_0094EAB0(bool b)
{
    if (!b)
        obj->FUN_009B3C00();
    Child* c = &child;
    flag = b;
    Node* n = (Node*)c->Find(0x1a);
    if (n) {
        n->Attach(this);
        n->table->fn(n, 0);
    }
}
