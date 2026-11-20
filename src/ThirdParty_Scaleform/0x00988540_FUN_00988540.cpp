#include <string.h>
struct WideBuf { wchar_t* data; bool Resize(unsigned); };
class ScaleformUnknown {
public:
 wchar_t* unk00; unsigned unk04; int pad08[3];
 struct PointerArray { ScaleformUnknown** data; int count; };
 int FUN_009884B0();
 wchar_t* FUN_00984FC0(unsigned index);
 int FUN_009850D0();
 int FUN_00985120();
 void FUN_00988540(WideBuf* out);
};
__declspec(noinline) wchar_t* ScaleformUnknown::FUN_00984FC0(unsigned index) {
 if (unk00 != 0 && index < unk04) return unk00 + index;
 return 0;
}
__declspec(noinline) int ScaleformUnknown::FUN_009850D0() {
 if (unk04 > 0) { if (*FUN_00984FC0(unk04-1) == 0) return 1; }
 return 0;
}
__declspec(noinline) int ScaleformUnknown::FUN_00985120() {
 unsigned value = unk04;
 if (value > 0 && FUN_009850D0()) --value;
 return value;
}
__forceinline bool valid(ScaleformUnknown::PointerArray* p, int i) { return p && i >= 0 && i < p->count; }
// Copies the concatenated strings into the destination buffer.
// FUNCTION: 0x00988540
void ScaleformUnknown::FUN_00988540(WideBuf* out) {
 out->Resize(FUN_009884B0()+1);
 PointerArray* p = (PointerArray*)((char*)this + 0x14);
 int i=0, pos=0;
 while (valid(p,i)) {
   
   int n = p->data[i]->FUN_00985120();
   memcpy(out->data+pos, p->data[i]->unk00, n*2);
   pos += n;
   if (i < p->count) ++i;
 }
 out->data[pos]=0;
}


