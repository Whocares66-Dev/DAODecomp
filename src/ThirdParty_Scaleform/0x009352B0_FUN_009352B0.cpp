#include <string.h>
class GASEnvironment;
class RefObj { public: char* text; int pad[2]; int refs; int pad10; unsigned length; void FUN_009802B0() throw(); };
struct StringRef { RefObj* p; ~StringRef() throw() { RefObj* tmp = p; if (--tmp->refs == 0) tmp->FUN_009802B0(); } };
class GASValue { public: unsigned char tag; char pad[15]; GASValue() : tag(0) {} void FUN_00983360(); StringRef FUN_00983980(GASEnvironment*, int) const; };
class RefThingCtor { public: void* FUN_00983240(GASEnvironment*); };
struct State { char pad[24]; GASEnvironment* env; char* FUN_00983430(unsigned); };

void FUN_009351F0(void*, void*, void*, int*);
void FUN_00933BE0(State*, const char*, ...) throw();
struct Vtable { void* pad[13]; bool (__thiscall *call)(void*, void*, void*, GASValue*); };
struct Object { Vtable* vtable; __forceinline bool Invoke(void* p, char* n, GASValue& v) { return vtable->call(this,p,n+0x140,&v); } };
// Prints a value, invoking its formatter when applicable.
// FUNCTION: 0x009352B0
void FUN_009352B0(State* state) {
 char buffer[2000];


 Object* object = (Object*)((RefThingCtor*)state->FUN_00983430(0))->FUN_00983240(state->env);
 if (object) {
  GASValue value;
  char* p = (char*)state->env + 0x78;
  if (object->Invoke(p, *(char**)p, value) && (value.tag == 8 || value.tag == 11)) {
   GASValue result;
   FUN_009351F0(&value, &result, object, (int*)state->env);
   { StringRef str = result.FUN_00983980(state->env, -1);
   FUN_00933BE0(state, "%s\n", str.p->text);

   }
   if (result.tag >= 5) result.FUN_00983360();
   if (value.tag >= 5) value.FUN_00983360();
   return;
  }
  if (value.tag >= 5) value.FUN_00983360();
 }
 StringRef str = ((GASValue*)state->FUN_00983430(0))->FUN_00983980(state->env, -1);
 unsigned n = str.p->length < 2000 ? str.p->length : 1999;
 strncpy_s(buffer, 2000, str.p->text, n);
 buffer[n] = 0;
 for (char* p = buffer; *p; ++p) if (*p == '\r') *p = '\n';
 if (str.p->length < 2000) FUN_00933BE0(state, "%s\n", buffer);
 else FUN_00933BE0(state, "%s ...<truncated>\n", buffer);

}
