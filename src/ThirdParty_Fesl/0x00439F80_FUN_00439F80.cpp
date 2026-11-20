struct Node { Node* right; Node* left; Node* parent; unsigned char color; unsigned value; };
typedef Node TreeNode;
struct Result { Node* node; bool inserted; Result(Node* n, bool b): node(n), inserted(b) {} };
__declspec(noinline) TreeNode* FUN_00421120(TreeNode* node)
{
    TreeNode* parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->right;

    TreeNode* r = node->left;
    if (r != 0) {
        while (r->right != 0)
            r = r->right;
        return r;
    }
    TreeNode* p;
    p = node->parent;
    if (node == p->left) {
        do {
            node = p;
            p = p->parent;
        } while (node == p->left);
    }
    return p;
}

struct Tree { int unk0; Node* head; Node* first; Node* root; Result FUN_00439F80(unsigned*, int); };

void __fastcall FUN_00439520(Tree*, void*, Node**, Node*, unsigned*, char);
// The insertion helper does not consume edx; use its ecx-and-stack ABI
// through a function pointer without inventing a member function.
// Searches the tree and inserts the value if it is absent.
// FUNCTION: 0x00439F80
Result Tree::FUN_00439F80(unsigned* value, int unused) {
    Node* x = root;
    Node* y = (Node*)&head;
    bool less = true;
    while (x) {
        y = x;
        less = *value < x->value;
        if (less) x = x->left; else x = x->right;
    }
    Node* parent = y;
    if (less) {
        if (y != first) {
            y = FUN_00421120(y);
        } else {
            goto insertFirst;
        }
    }
    if (y->value < *value) goto insertParent;
    return Result(y, false);
insertFirst:
    typedef void (__thiscall *InsertFn)(Tree*, Node**, Node*, unsigned*, char);
    ((InsertFn)&FUN_00439520)(this, (Node**)&value, y, value, 0);
    return Result((Node*)value, true);
insertParent:
    ((InsertFn)&FUN_00439520)(this, (Node**)&value, parent, value, 0);
    return Result((Node*)value, true);
}
