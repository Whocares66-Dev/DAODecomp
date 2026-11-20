class ScaleformUnknown {
public:
 int unk00[5];
 struct PointerArray { ScaleformUnknown** data; int count; };
 int FUN_009884B0();
 int FUN_00985120();
};
__forceinline bool valid(ScaleformUnknown::PointerArray* p, int i) { return p && i >= 0 && i < p->count; }
// Sums the results for the pointers in the array at offset 0x14.
// FUNCTION: 0x009884B0
int ScaleformUnknown::FUN_009884B0() {
 int result = 0;
 PointerArray* p = (PointerArray*)((char*)this + 0x14);
 for (int i=0; valid(p,i); ++i)
   result += p->data[i]->FUN_00985120();
 return result;
}
