#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct GASEnvironment { int pad[0x78/4]; };
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct GASValue { int* FUN_00983980(int*, GASEnvironment*, int) const; };
struct Value { unsigned char type; char pad[3]; unsigned char data; void FUN_00983360(); };
struct Object {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28();
 virtual unsigned char vf2C(void*, int*, int);
};
struct State { int unk0; Value* result; Object* object; int pad[3]; GASEnvironment* env; GASValue* FUN_00983430(unsigned); };
// Evaluates a string argument through virtual slot 11 and stores the boolean result.
// FUNCTION: 0x0099B010
void FUN_0099B010(const State& args) {
 RefObj* str;
 State* self = (State*)&args;
 GASEnvironment* env = self->env; __assume(env != 0);
 void* context = env ? (char*)env + 0x78 : 0;
 int* vtable = *(int**)self->object;
 unsigned char result = ((unsigned char (__thiscall *)(Object*, void*, int*, int))vtable[11])(self->object, context, self->FUN_00983430(0)->FUN_00983980((int*)&str, env, -1), 0);
 Value* out = self->result;
 out->FUN_00983360();
 out->data = result;
 out->type = 2;
 RefObj* ref = str;
 --ref->refs;
 _ReadWriteBarrier();
 if (ref->refs == 0) ref->FUN_009802B0();
}



