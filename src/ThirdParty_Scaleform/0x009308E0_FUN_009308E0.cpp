struct Value { unsigned char type; char pad[3]; unsigned char flag; void FUN_00983360(); double FUN_00983A20(void*); };
struct State { char pad0[4]; Value* result; char pad8[16]; void* unk18; int unk1C; char* FUN_00983430(unsigned); };
union Bits { double d; unsigned __int64 q; struct { unsigned lo, hi; } bits; };
__forceinline bool isNan(double d) { Bits u; u.d=d; return (u.q & 0x7ff0000000000000ui64)==0x7ff0000000000000ui64 && (u.q & 0xfffffffffffffui64)!=0; }
__forceinline bool isNegInf(double d) { Bits u; u.d=d; return u.q==0xfff0000000000000ui64; }
__forceinline bool isPosInf(double d) { Bits u; u.d=d; return u.q==0x7ff0000000000000ui64; }
// Tests whether the first argument is a finite number and writes a boolean result.
// FUNCTION: 0x009308E0
void FUN_009308E0(State* s) {
 if (s->unk1C >= 1) {
  double d = ((Value*)s->FUN_00983430(0))->FUN_00983A20(s->unk18);
  if (!isNan(d) && !isNegInf(d) && !isPosInf(d)) {
   Value* v=s->result; v->FUN_00983360(); v->flag=1; v->type=2; return;
  }
 }
 Value* v=s->result; v->FUN_00983360(); v->flag=0; v->type=2;
}
