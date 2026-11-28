extern int DAT_00AE5858;
void *__stdcall FUN_0041CE80(unsigned, int);
// The shared allocator ignores ECX, but this call site supplies its context.
typedef void *(__thiscall *AllocateCall)(void *, unsigned, int);
struct Node
{
    Node *left, *right, *parent;
    char color;
    char pad[3];
    int vtable, unk14, unk18, unk1C, unk20, unk24;
};
struct FeslTree
{
    char pad[24];
    Node *FUN_00442E20(Node *, Node *);
    Node *FUN_00442EE0(Node *, Node *);
};
// Copies a tree branch and links its nodes to their new parents.
// FUNCTION: 0x00442EE0
Node *FeslTree::FUN_00442EE0(Node *src, Node *parent)
{
    Node *root = FUN_00442E20(src, parent);
    if (src->left)
        root->left = FUN_00442EE0(src->left, root);
    Node *p = src->right;
    Node *prev = root;
    if (p)
    {
        do
        {
            Node *n = (Node *)reinterpret_cast<AllocateCall>(FUN_0041CE80)((char *)this + 0x18, 0x28, 0);
            int *value = &n->vtable;
            if (value)
            {
                value[0] = (int)&DAT_00AE5858;
                value[2] = p->unk18;
                value[3] = p->unk1C;
                value[4] = p->unk20;
                value[5] = p->unk24;
            }
            n->left = 0;
            n->right = 0;
            n->parent = prev;
            n->color = p->color;
            prev->right = n;
            if (p->left)
                n->left = FUN_00442EE0(p->left, n);
            p = p->right;
            prev = n;
        } while (p);
    }
    return root;
}
