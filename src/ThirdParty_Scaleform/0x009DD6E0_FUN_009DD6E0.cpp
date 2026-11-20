namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class ScaleformObject {
public:
 int unk0, unk4, unk8, unkC; unsigned unk10, unk14, unk18;
 int pad1C[21]; unsigned unk70, unk74; void* unk78;
 void FUN_009DD630();
 void FUN_009DD6E0(int, int, int, unsigned, unsigned);
};
// Initializes dimensions and resizes the associated storage.
// FUNCTION: 0x009DD6E0
void ScaleformObject::FUN_009DD6E0(int a, int b, int c, unsigned d, unsigned e) {
 FUN_009DD630();
 unk4 = a; unk10 = d; unk8 = b; unkC = c; unk14 = e; unsigned q = d / e; unk18 = q;
 unsigned count = unk18 * b;
 (volatile unsigned&)unk70 = 0;
 if (count > unk74) {
  if (unk78) GMemory::Free(unk78);
  unk74 = count;
  void* ptr = count ? GMemory::Alloc(count * 48) : 0;
  unk78 = ptr;
 }
 unk70 = count;
}
