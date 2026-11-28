struct Node;
struct NodeVT
{
    void(__thiscall *f0)(Node *);
    void(__fastcall *f1)(Node *, int);
};
struct Node
{
    int pad[2];
    NodeVT *vt;
};
struct Counted
{
    int refCount;
};
struct FUN_0097B320_t
{
    void ReleasePair();
};
struct Inner
{
    void Assign(const void *p);
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}
void __stdcall FUN_00980E50_dummy();

struct Holder
{
    Node *node;
    Counted *cnt;
    char rest[4];
    Holder *Assign(const Holder &o);
};
void __stdcall FUN_00980E50(const void *p);
struct RestT
{
    void Assign(const void *p);
};

// Assigns a (node, refcount, rest) triple, releasing the old one.
// FUNCTION: 0x0094F1F0
Holder *Holder::Assign(const Holder &o)
{
    if (o.node)
        o.node->vt->f0(o.node);
    if (node)
        node->vt->f1(node, 0);
    node = o.node;
    Counted *n = o.cnt;
    if (n)
        n->refCount++;
    Counted *old = cnt;
    if (old)
    {
        if (--old->refCount <= 0)
        {
            ((FUN_0097B320_t *)old)->ReleasePair();
            GMemory::Free(old);
        }
    }
    cnt = o.cnt;
    ((RestT *)rest)->Assign(o.rest);
    return this;
}
