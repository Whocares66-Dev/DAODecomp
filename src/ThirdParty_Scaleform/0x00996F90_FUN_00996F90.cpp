struct Item {
 unsigned flags; char pad4[8]; int value; char pad10[4];
 union { struct { unsigned short a,b; char pad18[2]; unsigned short c; char pad1c; signed char d; } small; struct { unsigned a,b; char pad1c[10]; unsigned short c; short d; } big; } u;
};
struct Output { unsigned a,b,c,d; int e,f; };
struct Array { Item** items; unsigned count; };
__forceinline unsigned char Flag(Item* p) { unsigned char r = (unsigned char)(p->flags >> 31); return r & 1; }
float __fastcall FUN_00990C20(int*);
class ScaleformObject { public: char pad0[0x2c]; Array arr; bool ProcessFlags(); bool FUN_00996F90(int, Output*); };
// Extracts an item's values into an output record.
// FUNCTION: 0x00996F90
bool ScaleformObject::FUN_00996F90(int index, Output* out) {
 if (out) {
  ProcessFlags();
  Array* a = &arr;
  if (a && (unsigned)index < a->count && index >= 0) {
   Item* p = a->items[index];
   float f = Flag(p) ? (float)p->u.small.c : (float)p->u.big.c;
   out->c = (unsigned)(float)f;
   out->d = (unsigned)FUN_00990C20((int*)p);
   out->a = Flag(p) ? p->u.small.a : p->u.big.a;
   out->b = Flag(p) ? p->u.small.b : p->u.big.b;
   out->f = Flag(p) ? p->u.small.d : p->u.big.d;
   float v = Flag(p) ? (float)p->value : (float)p->value;
   out->e = (int)v;
   return true;
  }
 }
 return false;
}




