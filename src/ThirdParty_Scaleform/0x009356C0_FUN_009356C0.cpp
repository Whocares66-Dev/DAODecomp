struct Node;
struct NodeOps {
    void (__fastcall *addRef)(Node*);
    void (__fastcall *release)(Node*, int);
};
struct Node { int unk0; int unk4; NodeOps* ops; };
struct Elem { Node* node; char flag; int value; };
struct ElemArray {
    Elem* data;
    unsigned size;
    void FUN_00934BF0(unsigned n);
    void Assign(const ElemArray& other);
};


// Copy-assigns an array of ref-counted elements.
// FUNCTION: 0x009356C0
void ElemArray::Assign(const ElemArray& other)
{
    FUN_00934BF0(other.size);
    for (unsigned i = 0; i < size; i++) {
        Elem* s = &other.data[i];
        Elem* d = &data[i];
        if (s->node) s->node->ops->addRef(s->node);
        if (d->node) d->node->ops->release(d->node, 0);
        d->node = s->node;
        d->flag = s->flag;
        d->value = s->value;
    }
}
