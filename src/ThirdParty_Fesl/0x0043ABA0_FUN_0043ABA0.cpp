struct Node { Node* right; Node* left; Node* parent; unsigned char color; unsigned key; };
typedef Node TreeNode;
struct Result { Node* node; bool inserted; };
struct Tree { int unk0; Node* head; Node* first; Node* root; int unk10; int count; Result FUN_00439F80(unsigned*, int); Node** FUN_0043ABA0(Node**, Node*, unsigned*, int); };
TreeNode* FUN_004210E0(TreeNode*);
void __fastcall FUN_00439520(Tree*, void*, Node**, Node*, unsigned*, char);
typedef void (__thiscall *InsertFn)(Tree*, Node**, Node*, unsigned*, char);
// Inserts a value using a hint when it lies between neighboring tree nodes.
// FUNCTION: 0x0043ABA0
Node** Tree::FUN_0043ABA0(Node** out, Node* hint, unsigned* valueArg, int unused) {
    unsigned* value;
    Node* firstNode = head;
    if (hint == firstNode || hint == (Node*)&head) {
        if (count == 0) { value = (unsigned* volatile&)valueArg; goto fallback; }
        value = (unsigned* volatile&)valueArg;
        if (firstNode->key < *value) {
            ((InsertFn)&FUN_00439520)(this, out, firstNode, value, 0);
            return out;
        }
    } else {
        Node* next = FUN_004210E0(hint);
        value = (unsigned* volatile&)valueArg;
        if (hint->key < *value && *value < next->key) {
            if (hint->right) {
                ((InsertFn)&FUN_00439520)(this, out, next, value, 1);
                return out;
            }
            ((InsertFn)&FUN_00439520)(this, out, hint, value, 0);
            return out;
        }
    }
fallback:
    *(char*)&valueArg = 0;
    *out = FUN_00439F80(value, (int)valueArg).node;
    return out;
}







