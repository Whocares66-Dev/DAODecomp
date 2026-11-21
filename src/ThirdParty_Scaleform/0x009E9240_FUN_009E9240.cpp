struct Value12 { unsigned a,b,c; };
struct FUN_009E5FB0_Class { unsigned index; char pad[16]; Value12* FUN_009E4A60(); void FUN_009E5FB0(const Value12&); };
struct FUN_009E5F70 { unsigned count; char pad[16]; void FUN_009E5F70_method(unsigned*); };
void __fastcall FUN_009E8FA0(int*);
struct FUN_009E9240_Class {
 char pad0[5]; char enabled; char pad6[0x1ae];
 FUN_009E5FB0_Class values; FUN_009E5F70 one; FUN_009E5F70 two;
 char pad1[0x14]; unsigned end; int unk208, unk20c, unk210;
 bool FUN_009E4150(unsigned); void FUN_009E8FC0(unsigned,unsigned,unsigned);
 void FUN_009E9240(unsigned,unsigned,unsigned);
};
// Processes a triangle and appends its unflagged indices.
// FUNCTION: 0x009E9240
void FUN_009E9240_Class::FUN_009E9240(unsigned a, unsigned b, unsigned c) {
 unsigned x = a & 0xbfffffff;
 unsigned y = b & 0xbfffffff;
 unsigned z = c & 0xbfffffff;
 Value12 v = {x,y,z};
 if (x == y || y == z || z == x) return;
 if (enabled) {
  if (values.index == end) { FUN_009E8FC0(a,b,c); goto append; }
  Value12* p = values.FUN_009E4A60();
  if (((p->b == y && p->a == z) || (p->c == z && p->a == y)) && FUN_009E4150(a)) {
   if ((unsigned char)(a >> 30) & 1) one.FUN_009E5F70_method(&v.a);
   else two.FUN_009E5F70_method(&v.a);
  } else {
   if (one.count > 3 && two.count > 3 && unk208 > 1) {
    if (end < values.index) values.index = end;
    FUN_009E8FA0((int*)this);
   }
   one.count = 0; two.count = 0; unk208 = 0; unk20c = 0; unk210 = 0;
   end = values.index;
   FUN_009E8FC0(a,b,c);
  }
 }
append:
 values.FUN_009E5FB0(v);
}
