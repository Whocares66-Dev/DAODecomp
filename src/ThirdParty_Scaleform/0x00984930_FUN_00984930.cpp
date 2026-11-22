#include <intrin.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)

struct RefObj { int pad[3]; int refs; void FUN_009802B0() throw(); };
struct StrRef { RefObj* ref; ~StrRef() throw() { RefObj* p=ref; if (--p->refs == 0) p->FUN_009802B0(); } bool FUN_0092F920(const StrRef&) const throw(); bool FUN_0092F970(const StrRef&) const throw(); };
struct ResolvedValue;
struct GASValue {
 unsigned char type; unsigned char unk1,unk2,unk3; union { bool boolean; int unk4; }; union { struct { int unk8,unkC; }; double number; };
 GASValue() throw() { type=0; } GASValue(bool b) throw() { type=2; boolean=b; }
 
 ResolvedValue FUN_00983FA0(GASEnvironment*,int) const throw();
 StrRef* FUN_00983980(StrRef*,GASEnvironment*,int) const throw();
 double FUN_00983A20(GASEnvironment*) const throw(); void FUN_00983360() throw();
 bool FUN_00984420(GASEnvironment*,const GASValue*) const throw();
 GASValue FUN_00984930(GASEnvironment*,const GASValue*,int) const;
};
struct ResolvedValue : GASValue { ~ResolvedValue() throw() { if(type>=5) FUN_00983360(); } };
bool FUN_0092A970(double) throw(); bool FUN_0092FD70(double) throw(); bool FUN_0092FDA0(double) throw(); bool FUN_009B2A10(double) throw(); bool FUN_009B2AB0(double) throw();
__forceinline bool IsNaN(double x) { union { double d; __int64 q; } u; u.d=x; return (u.q&0x7ff0000000000000LL)==0x7ff0000000000000LL && (u.q&0xfffffffffffffLL)!=0; }
__forceinline bool NumericLess(double x,double y) {
 if(x==y) { _ReadWriteBarrier(); return false; }
 return ((FUN_009B2AB0(x)&&FUN_009B2A10(y)) || (FUN_009B2AB0(y)&&FUN_009B2A10(x)) || FUN_0092FD70(x)) ? false : FUN_0092FD70(y) ? true : FUN_0092FDA0(y) ? false : FUN_0092FDA0(x) ? true : x<y;
}

// Compares resolved values using string ordering or numeric ordering.
// FUNCTION: 0x00984930
GASValue GASValue::FUN_00984930(GASEnvironment* env,const GASValue* other,int dir) const {
 if(!dir) return GASValue(FUN_00984420(env,other));
 ResolvedValue a=FUN_00983FA0(env,0), b=other->FUN_00983FA0(env,0);
 if(a.type==5 && b.type==5) {
  if(dir<0) { StrRef y,x; return GASValue(a.FUN_00983980(&x,env,-1)->FUN_0092F920(*b.FUN_00983980(&y,env,-1))); }
  else { StrRef y,x; return GASValue(a.FUN_00983980(&x,env,-1)->FUN_0092F970(*b.FUN_00983980(&y,env,-1))); }
 }
 if(const_cast<const unsigned char&>(reinterpret_cast<const volatile unsigned char&>(env->unk7c))>6 && (!a.type || !b.type)) return GASValue();
 double x,y;
 if(dir<0) { x=a.FUN_00983A20(env); y=b.FUN_00983A20(env); }
 else { y=a.FUN_00983A20(env); x=b.FUN_00983A20(env); }
 if(IsNaN(x)||FUN_0092A970(y)) return GASValue();
 return GASValue(NumericLess(x,y));
}

