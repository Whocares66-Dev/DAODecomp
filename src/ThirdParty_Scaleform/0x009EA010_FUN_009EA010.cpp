struct Item { float value; int unk4, unk8; unsigned unkC; };
struct Node { char pad0[0x14]; Item* unk14; };
struct Ref { int unk0; Node* unk4; };
struct Entry { int unk0; float unk4; };
class ScaleformState {
public:
 char pad0[0x128]; Entry** unk128;
 void FUN_009E6D30(Node*, unsigned);
 void FUN_009E7010(Ref*, unsigned);
 void FUN_009E7220(Ref*, unsigned);
 void FUN_009EA010(Ref*, unsigned, unsigned);
};
// Updates the associated item or dispatches a change.
// FUNCTION: 0x009EA010
void ScaleformState::FUN_009EA010(Ref* ref, unsigned index, unsigned flags) {
 if (ref && ref->unk4) {
  Node* node = ref->unk4;
  Item* item = node->unk14;
  if (item) {
  unsigned n = index & 0xbfffffff;
  if (item->value == unk128[n >> 10][n & 0x3ff].unk4) { item->unkC = n; return; }
  if (index & 0x40000000) FUN_009E7010(ref, index);
  else FUN_009E7220(ref, index);
  } else FUN_009E6D30(node, index);
 }
}

