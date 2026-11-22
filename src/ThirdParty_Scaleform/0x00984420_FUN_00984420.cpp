struct GASEnvironment;
struct RefObj { char pad[12]; int refs; void FUN_009802B0() throw(); __forceinline void Release() { if(--refs==0) FUN_009802B0(); } };
namespace Multithreading { template<class T> struct SynchSafePointer { int p; bool operator==(const SynchSafePointer&) const; }; }
#pragma pack(push, 4)
struct GASValue {
 unsigned char type; unsigned char pad1, pad2, pad3; union { double number; int integer; RefObj* object; Multithreading::SynchSafePointer<int> safe; }; int unkC;
 GASValue() throw() { type=0; }
 GASValue(double d) throw() { number=d; type=3; }
 ~GASValue() throw() { if(type>=5) FUN_00983360(); }
 void FUN_00983360() throw();
 bool FUN_00982910() throw();
 double FUN_00983A20(GASEnvironment*) throw();
 int FUN_00983C00(GASEnvironment*) throw();
 int* FUN_00982D00(GASEnvironment*) throw();
 int* FUN_00983980(int*, GASEnvironment*, int) const;
 GASValue FUN_00983FA0(GASEnvironment*, int) throw();
 void Set(double) throw();
 bool FUN_00984420(GASEnvironment*, GASValue*) throw();
};
#pragma pack(pop)
struct GFxTagByte { bool IsTag8Or11() const; };
bool __fastcall FUN_0092FA40(const unsigned char*);
bool FUN_0092A970(double x)
{
    union { double d; __int64 q; } u;
    u.d = x;
    if ((u.q & 0x7ff0000000000000LL) == 0x7ff0000000000000LL && (u.q & 0xfffffffffffffLL) != 0)
        return 1;
    return 0;
}

template<class T> __forceinline bool EqualValues(const T& a,const T& b) { return a==b; }
__forceinline bool EqualNumbers(const double& a,const double& b) { return a==b; }
// Compares two tagged values, coercing them where necessary.
// FUNCTION: 0x00984420
bool GASValue::FUN_00984420(GASEnvironment* env, GASValue* other) throw() {
 union { double n; RefObj* temp; };
 unsigned char leftType=type;
 bool a=leftType==0 || leftType==1;
 unsigned char rightType=other->type;
 bool b=rightType==0 || rightType==1;
 if (a || b) { return a==b; }
 switch(leftType) {
 case 5:
  if(FUN_0092FA40(&other->type)) { return GASValue(FUN_00983A20(env)).FUN_00984420(env,other); }
  if(rightType==2) { return FUN_00984420(env,&GASValue(other->FUN_00983A20(env))); }
  if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) {
   RefObj* p=object; ++p->refs; RefObj** q=(RefObj**)other->FUN_00983980((int*)&temp,env,-1); bool eq=p==*q;
   p->Release(); temp->Release(); return eq;
  } else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
 case 3:
  if(rightType==2) { n=other->FUN_00983A20(env); }
  else if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) { n=other->FUN_00983A20(env); }
  else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
  if(FUN_0092A970(number) && FUN_0092A970(n)) return true;
  if(FUN_0092A970(number) || FUN_0092A970(n)) return false;
  return EqualNumbers(number,n);
 case 4: {
  if(rightType==3) { GASValue t; t.Set((double)integer); return t.FUN_00984420(env,other); }
  int converted;
  if(rightType==2) converted=other->FUN_00983C00(env);
  else if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) converted=other->FUN_00983C00(env);
  else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
  return integer==converted;
 }
 case 2: { return GASValue(FUN_00983A20(env)).FUN_00984420(env,other); }
 case 6: case 8:
  if(!FUN_0092FA40(&other->type) && rightType!=5 && rightType!=2) {
   if(type==6 && rightType==6) return integer==other->integer;
   if(type==8 && rightType==8) return safe==other->safe;
   return false;
  } else { GASValue t=FUN_00983FA0(env,0); if(t.FUN_00982910()) return t.FUN_00984420(env,other); return false; }
 case 7:
  if(rightType!=7) return false;
  if(object && other->object) { int* p=other->FUN_00982D00(env); return *FUN_00982D00(env)==*p; }
  return EqualValues(object,other->object);
 default: return leftType==rightType;
 }
}









