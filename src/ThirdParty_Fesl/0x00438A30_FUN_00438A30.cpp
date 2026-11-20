namespace Physics { class MemoryReadStream { public: void vfunction8(const MemoryReadStream&); }; }
class FeslBuffer { public: const char* unk0; const char* unk4; const char* unk8; Physics::MemoryReadStream unkC; void FUN_00433270(const char*, const char*); };
struct Pair { FeslBuffer a, b; };
// Copies pairs of buffers into an output range.
// FUNCTION: 0x00438A30
Pair** FUN_00438A30(Pair** out, Pair* first, Pair* last, Pair* dest) {
 *out = dest;
 if (first != last) {
 const char** src = &first->b.unk4;
 while (first != last) {
  Pair* p = *out;
  if (p) {
   p->a.unk0 = 0; p->a.unk4 = 0; p->a.unk8 = 0;
   p->a.unkC.vfunction8(*(Physics::MemoryReadStream*)(src - 2));
   p->a.FUN_00433270(first->a.unk0, src[-4]);
   FeslBuffer* q = &p->b;
   q->unk0 = 0; q->unk4 = 0; q->unk8 = 0;
   q->unkC.vfunction8(*(Physics::MemoryReadStream*)(src + 2));
   q->FUN_00433270(src[-1], src[0]);
  }
  ++*out; ++first; src += 8;
 }
 }
 return out;
}


