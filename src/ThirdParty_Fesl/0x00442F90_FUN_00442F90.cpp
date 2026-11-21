struct TreeNode { TreeNode* left; TreeNode* right; TreeNode* parent; int color; unsigned key; };
struct Tree { int unk0; TreeNode* head; TreeNode* first; TreeNode* root; int unk10; int count; struct Allocator { void* FUN_0041CE80(unsigned, int); } allocator; };
struct Result { TreeNode* node; bool inserted; };
TreeNode* FUN_00421120(TreeNode*);
void FUN_00421200(TreeNode*, TreeNode*, void*, int);
// Inserts a key into an ordered tree if it is absent.
// FUNCTION: 0x00442F90
void __fastcall FUN_00442F90(Tree* self, void*, Result* out, unsigned* key, int unused) {
 TreeNode* parent = (TreeNode*)&self->head;
 TreeNode* node = self->root;
 bool less = true;
 while (node) { parent = node; less = *key < node->key; node = less ? node->right : node->left; }
 TreeNode* insertionParent = parent;
 if (less) {
  if (parent != self->first) { parent = FUN_00421120(parent); } else {
   int side = parent != (TreeNode*)&self->head && *key >= parent->key;
   TreeNode* n = (TreeNode*)self->allocator.FUN_0041CE80(20, 0);
   if (&n->key) n->key = *key;
   FUN_00421200(n, parent, &self->head, side);
   ++self->count; out->node = n; out->inserted = true; return;
  }
 }
 if (parent->key < *key) {
  int side = insertionParent != (TreeNode*)&self->head && *key >= insertionParent->key;
  TreeNode* n = (TreeNode*)self->allocator.FUN_0041CE80(20, 0);
  if (&n->key) n->key = *key;
  FUN_00421200(n, insertionParent, &self->head, side);
  ++self->count; out->node = n; out->inserted = true; return;
 }
 out->node = parent; out->inserted = false;
}


