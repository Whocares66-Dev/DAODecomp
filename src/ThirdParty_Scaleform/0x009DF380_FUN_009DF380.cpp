struct CopyData {
    unsigned used, unk4, unk8, unkC;
    CopyData *left, *right;
    unsigned short x, y, w, h;
    unsigned short unk20, unk22;
};
// The class identities are not yet known; ecx and the allocator at +0x60 establish member calls.
struct {
    unsigned minimum;
    unsigned unk4[23];
    struct { CopyData* FUN_009DF170(const CopyData*); } allocator;
    // Recursively finds a fitting rectangle and splits any remaining space.
    // FUNCTION: 0x009DF380
    __declspec(noinline) CopyData* FUN_009DF380(unsigned w, unsigned h, CopyData* node)
    {
        if (node->used) {
            CopyData* result = 0;
            if (node->left) result = FUN_009DF380(w, h, node->left);
            if (!result && node->right) result = FUN_009DF380(w, h, node->right);
            return result;
        }
        if (w > node->w || h > node->h) return 0;
        unsigned dw = node->w - w;
        unsigned dh = node->h - h;
        if (dw >= minimum || dh >= minimum) {
            if (dw > dh) {
                node->left = allocator.FUN_009DF170(node);
                node->left->x = node->x + w;
                node->left->w = dw;
                if (dh >= minimum) {
                    node->right = allocator.FUN_009DF170(node);
                    node->right->left = 0;
                    node->right->y = node->y + h;
                    node->right->h = dh;
                    node->right->w = w;
                }
            } else {
                node->left = allocator.FUN_009DF170(node);
                node->left->y = node->y + h;
                node->left->h = dh;
                if (dw >= minimum) {
                    node->right = allocator.FUN_009DF170(node);
                    node->right->left = 0;
                    node->right->x = node->x + w;
                    node->right->w = dw;
                    node->right->h = h;
                }
            }
        }
        node->w = w;
        node->h = h;
        return node;
    }
} rectanglePacker;
CopyData* ForceEmission(unsigned w, unsigned h, CopyData* node) { return rectanglePacker.FUN_009DF380(w,h,node); }

