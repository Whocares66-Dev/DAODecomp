namespace Multithreading {
template<class T> struct SynchSafePointer { int data[3]; bool operator==(const SynchSafePointer& other) const; };
}
struct Node {
 Node* next; int unk04; int unk08; int unk0C; unsigned unk10; int unk14; short unk18; char pad1A[6]; Multithreading::SynchSafePointer<int> unk20; int unk2C;
};
struct Bucket { Node* first; int unk04; int unk08; };
// Searches a bucket for a node matching the supplied fields.
// FUNCTION: 0x0094E570
Node* __fastcall FUN_0094E570(Bucket* buckets, void*, int index, const Node* key) {
 Node* p = buckets[index].first;
 while (p) {
  if (p->unk04 == key->unk04 && p->unk0C == key->unk0C && p->unk08 == key->unk08 && p->unk2C == key->unk2C && p->unk20 == key->unk20 && p->unk10 == key->unk10 && (!(p->unk10 & 0x20000) || p->unk18 == key->unk18)) return p;
  p = p->next;
 }
 return 0;
}
