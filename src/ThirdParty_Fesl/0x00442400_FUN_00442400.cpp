struct FeslValue { int unk0, unk4; __int64 unk8, unk10; bool FUN_004424F0(const FeslValue&); };
struct TreeNode { TreeNode *left, *right, *parent; unsigned char color; char pad[3]; FeslValue value; };
TreeNode* FUN_00421120(TreeNode*);
struct Result { TreeNode* node; bool inserted; };
struct FeslTree {
    int unk0; TreeNode *head, *first, *root;
    void FUN_00442370(TreeNode**, TreeNode*, FeslValue*, int);
    Result* FUN_00442400(Result*, FeslValue*, int);
};
bool FeslValue::FUN_004424F0(const FeslValue& other) {
    if (unk10 < other.unk10) return 1;
    return unk10 == other.unk10 && unk8 < other.unk8;

}



// Inserts a value into an ordered tree if it is absent.
// FUNCTION: 0x00442400
Result* FeslTree::FUN_00442400(Result* out, FeslValue* value, int unused) {
    FeslValue* key = value;
    TreeNode* node = root;
    TreeNode* parent = (TreeNode*)&head;
    bool less = true;
    while (node) {
        less = key->FUN_004424F0(node->value);
        parent = node;
        node = less ? node->right : node->left;
    }
    node = parent;
    if (less) {
        if (parent != first) {
            parent = FUN_00421120(parent);
        } else {
            FUN_00442370((TreeNode**)&value, node, key, 0);
            out->node = (TreeNode*)value; out->inserted = true; return out;
        }
    }
    if (parent->value.FUN_004424F0(*key)) {
        FUN_00442370((TreeNode**)&value, node, key, 0);
        out->node = (TreeNode*)value; out->inserted = true; return out;
    }
    out->node = parent; out->inserted = false; return out;
}
