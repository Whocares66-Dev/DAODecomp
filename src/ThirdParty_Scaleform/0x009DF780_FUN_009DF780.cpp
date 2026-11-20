struct Node;
struct Item;
struct Rect { unsigned short a,b,c,d; };
struct Node { int active; int pad04[3]; Node* left; Node* right; Rect rect; };
struct Parent { unsigned short unk0, unk2, unk4, unk6; int pad8[3]; Item* unk14; };
struct Item { int pad0[2]; Node* node; int padC[2]; Item* prev; Item* next; Parent* parent; unsigned short flags, unk22, unk24, unk26; };
struct Helper { void FUN_009DEB40(Node*); };
struct Owner { char pad0[0x38]; Item list; char pad60[0x7c-0x60]; Helper helper; void FUN_009DF730(Node*); void FUN_009DF780(Item*); };
// Clears a node tree and resets its associated item.
// FUNCTION: 0x009DF780
void Owner::FUN_009DF780(Item* item) {
 FUN_009DF730(item->node->left);
 FUN_009DF730(item->node->right);
 if (item->node->active) helper.FUN_009DEB40(item->node);
 unsigned short count = item->parent->unk6; if (count && item == item->parent->unk14) { item->unk24 += count; item->parent->unk6 = 0; }
 item->node->active = 0;
 Rect r = { item->unk22, item->parent->unk2, item->unk24, item->parent->unk4 };
 item->node->rect = r;
 item->node->left = 0;
 item->node->right = 0;
 item->unk26 = 0;
 if (item->flags & 0x4000) { item->flags &= 0xbfff; Item* sentinel = &list; item->next = sentinel->next; item->prev = sentinel; sentinel->next->prev = item; sentinel->next = item; }
}


