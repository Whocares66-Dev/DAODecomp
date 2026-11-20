struct NodeData { int unk0; unsigned unk4; };
struct Node { NodeData* unk0; };
struct Anonymous {
 Node* unk0; unsigned unk4;
 __forceinline bool Invalid() const {
  return !unk0 || !unk0->unk0 || unk4 > unk0->unk0->unk4;
 }
 bool FUN_00918000(const Anonymous* other);
};
// Compares positions, treating invalid positions as equal.
// FUNCTION: 0x00918000
bool Anonymous::FUN_00918000(const Anonymous* other) {
 if (Invalid() && other->Invalid()) return true;
 return unk0 == other->unk0 && unk4 == other->unk4;
}
