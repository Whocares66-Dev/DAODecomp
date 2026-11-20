struct Node;
struct NodeVt {
    void (__thiscall *addRef)(Node* self);
    void (__fastcall *release)(Node* self, int flag);
};
struct Node {
    int unk0;
    int unk4;
    NodeVt* vt;
};

struct Handle {
    int a;
    int b;
    Node* node;
    Handle* Assign(const Handle& o);
};

// Copy-assigns a handle: copies two words, addrefs the new node, releases the old one.
// FUNCTION: 0x00985F10
Handle* Handle::Assign(const Handle& o)
{
    a = o.a;
    b = o.b;
    Node* n = o.node;
    if (n)
        n->vt->addRef(n);
    if (node)
        node->vt->release(node, 0);
    node = o.node;
    return this;
}
