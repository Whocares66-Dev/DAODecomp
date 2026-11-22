#include <string.h>
struct GFxShapeNoStyles {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(unsigned*, unsigned*);
 bool FUN_00947F50(GFxShapeNoStyles* other);
};
struct Edge { int values[4]; unsigned count; };
struct State { unsigned char* unk0; unsigned unk4,unk8; int unkC,unk10,unk14,unk18; short* unk1C; int* unk20; float unk24; void FUN_00945CE0(Edge*); };
struct Target { GFxShapeNoStyles* source; unsigned unk4,unk8,unkC,unk10,unk14,unk18,unk1C; float unk20; Target(GFxShapeNoStyles*); void FUN_00946C10(unsigned*,unsigned*,unsigned*); void FUN_00946CB0(State*); };
State* __fastcall FUN_00946AB0(State*, void*, Target*);
// Compares two packed shape streams.
// FUNCTION: 0x00947F50
bool GFxShapeNoStyles::FUN_00947F50(GFxShapeNoStyles* other) {
 unsigned a=0,b=0;
 v18(&a,&b); unsigned c=0,d=0; other->v18(&c,&d);
 if (a!=c || b!=d) return false;
 Target x(this), y(other);
 while (x.unk18 < x.unk1C) {
  if (y.unk18 >= y.unk1C) return false;
  unsigned p[3],q[3];
  x.FUN_00946C10(&p[0],&p[1],&p[2]); y.FUN_00946C10(&q[0],&q[1],&q[2]);
  if (memcmp(p,q,12)) return false;
  State s,t; ((State* (__thiscall *)(State*, Target*))FUN_00946AB0)(&s,&x); ((State* (__thiscall *)(State*, Target*))FUN_00946AB0)(&t,&y);
  if ((float)(s.unkC*s.unk24) != (float)(t.unkC*t.unk24) || (float)(s.unk10*s.unk24) != (float)(t.unk10*t.unk24) || s.unk8 != t.unk8) return false;
  while (s.unk4 < s.unk8) {
   if (t.unk4 >= t.unk8) return false;
   Edge e,f; s.FUN_00945CE0(&e); t.FUN_00945CE0(&f);
   if (e.count != f.count || memcmp(e.values,f.values,e.count*4)) return false;
  }
  x.FUN_00946CB0(&s); y.FUN_00946CB0(&t);
 }
 return true;
}



