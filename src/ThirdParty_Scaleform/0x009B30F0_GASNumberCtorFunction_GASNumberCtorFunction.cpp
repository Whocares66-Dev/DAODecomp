// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct RefObj { int a,b,c,refs; void FUN_009802B0(); };
#pragma pack(push, 4)
struct Value { unsigned char type; double number; int unkC; void FUN_00983360(); };
#pragma pack(pop)
struct Entry { int a,b,c,refs; };
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
typedef Entry* (__thiscall *InternFn)(unsigned**, const char*, int, unsigned);
struct GASContext { int pad[0x23c/4]; __forceinline Entry* Intern(const char* name) { return ((InternFn)FUN_00980310)((unsigned**)((char*)this + 0x22c), name, strlen(name), 0); } };
template<class T> class __declspec(novtable) GRefCountBase { public: virtual ~GRefCountBase() {} int pad[3]; };
class __declspec(novtable) GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class __declspec(novtable) GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject() {} };
class GASNumberCtorFunction : public GASCFunctionObject { public: GASNumberCtorFunction(GASContext**); };
extern int FUN_009B2D20;
typedef double (*NumberGetter)();
struct NumberEntry { const char* name; NumberGetter get; };
extern NumberEntry DAT_00B50E9C[];
typedef void (__thiscall *SetMemberFn)(GASObjectInterface*, GASContext**, Entry**, Value*, unsigned char*);
// FUNCTION: 0x009B30F0
GASNumberCtorFunction::GASNumberCtorFunction(GASContext** context) : GASCFunctionObject(&FUN_009B2D20) {
 register int i = 0;
 while (DAT_00B50E9C[i].name) {
  unsigned char flags = 7;
  Value value; value.number = DAT_00B50E9C[i].get(); value.type = 3;
  const char* name = DAT_00B50E9C[i].name; GASContext* manager = (GASContext*)((char*)*context + 0x10);
  Entry* entry = manager->Intern(name);
  ++entry->refs;
  ((SetMemberFn)(*(void***)static_cast<GASObjectInterface*>(this))[12])(static_cast<GASObjectInterface*>(this), context, &entry, &value, &flags);
  RefObj* ref = (RefObj*)entry; --ref->refs; int* count = &ref->refs; if (!*count) ref->FUN_009802B0();
  if (value.type >= 5) value.FUN_00983360();
  ++i;
 }
}


