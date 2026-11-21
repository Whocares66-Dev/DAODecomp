#include <string.h>
struct RefObj { int a,b,c,refs; void FUN_009802B0(); };
#pragma pack(push, 4)
struct Value { unsigned char type; double number; int unkC; void FUN_00983360(); };
#pragma pack(pop)
struct Entry { int a,b,c,refs; };
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
struct GASContext { int pad[0x23c/4]; __forceinline Entry* Intern(const char* name) { return ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)((unsigned**)((char*)this + 0x22c), name, strlen(name), 0); } };
struct GASObjectInterface { virtual void vf00(); virtual void vf04(); virtual void GetKind(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vfunction13(GASContext**, Entry**, Value*, unsigned char*); };
template<class T> class __declspec(novtable) GRefCountBase { public: virtual ~GRefCountBase() {} int pad[3]; };
class __declspec(novtable) GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {};
class __declspec(novtable) GASCFunctionObject : public GASObject { public: GASCFunctionObject(int*); virtual ~GASCFunctionObject() {} };
class GASNumberCtorFunction : public GASCFunctionObject { public: GASNumberCtorFunction(GASContext**); };
extern int FUN_009B2D20;
struct NumberEntry { const char* name; double (*get)(); };
extern NumberEntry DAT_00B50E9C[];
// FUNCTION: 0x009B30F0
GASNumberCtorFunction::GASNumberCtorFunction(GASContext** context) : GASCFunctionObject(&FUN_009B2D20) {
 register int i = 0;
 while (DAT_00B50E9C[i].name) {
  unsigned char flags = 7;
  Value value; value.number = DAT_00B50E9C[i].get(); value.type = 3;
  const char* name = DAT_00B50E9C[i].name; GASContext* manager = (GASContext*)((char*)*context + 0x10);
  Entry* entry = manager->Intern(name);
  ++entry->refs;
  ((GASObjectInterface*)this)->vfunction13(context, &entry, &value, (unsigned char*)&flags);
  RefObj* ref = (RefObj*)entry; --ref->refs; int* count = &ref->refs; if (!*count) ref->FUN_009802B0();
  if (value.type >= 5) value.FUN_00983360();
  ++i;
 }
}


