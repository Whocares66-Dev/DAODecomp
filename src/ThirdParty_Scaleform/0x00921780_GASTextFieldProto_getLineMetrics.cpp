#include <new>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)

struct TypeObject; struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); }; struct TypeObject { TypeVtable* vtable; };
struct GASObject;

struct ValueMethods : Value { double FUN_00983A20(GASEnvironment*); void FUN_00984200(GASObject*); };

struct Args { int unk0; Value* result; TypeObject* object; int pad[3]; GASEnvironment* env; int count; Value* FUN_00983430(unsigned); };
struct Output { unsigned width, height, ascent, descent; int x, leading; };
struct ScaleformObject { bool FUN_00996F90(int, Output*); };
struct TextField { char pad[0x9c]; ScaleformObject* text; };
__forceinline bool query(TextField* field, int index, Output* out) { if (index < 0) return false; ScaleformObject* text = field->text; return text->FUN_00996F90(index, out); }
struct Arg;
struct Object { bool FUN_00920270(Arg*, const char*, Value*); };
struct RefOps { void* unk0; void (__fastcall *release)(GASObject*, int); };
struct GASObject { int pad[2]; RefOps* ops; int padC; Object object; GASObject(GASEnvironment*) throw(); };
void* FUN_00416D80(unsigned);
double FUN_00920130(double);
class GASTextFieldProto { public: static void getLineMetrics(Args*); };
// FUNCTION: 0x00921780
void GASTextFieldProto::getLineMetrics(Args* args) {
 if (args->object && args->object->vtable->getType(args->object)==4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   int index = (int)((ValueMethods*)args->FUN_00983430(0))->FUN_00983A20(args->env);
   Output out;
   
   if (query(field, index, &out)) {
    GASObject* p = (GASObject*)FUN_00416D80(0x30);
    if (p) p = new(p) GASObject(args->env); else p = 0;
    double storage[2]; Value& v = *(Value*)storage;
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.ascent); p->object.FUN_00920270((Arg*)&args->env->unk78,"ascent",&v); if(v.type>=5) v.FUN_00983360();
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.descent); p->object.FUN_00920270((Arg*)&args->env->unk78,"descent",&v); if(v.type>=5) v.FUN_00983360();
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.width); p->object.FUN_00920270((Arg*)&args->env->unk78,"width",&v); if(v.type>=5) v.FUN_00983360();
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.height); p->object.FUN_00920270((Arg*)&args->env->unk78,"height",&v); if(v.type>=5) v.FUN_00983360();
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.leading); p->object.FUN_00920270((Arg*)&args->env->unk78,"leading",&v); if(v.type>=5) v.FUN_00983360();
    v.type=3; *(double*)(v.pad + 3)=FUN_00920130((double)out.x); p->object.FUN_00920270((Arg*)&args->env->unk78,"x",&v); if(v.type>=5) v.FUN_00983360();
    ((ValueMethods*)args->result)->FUN_00984200(p); if(p) p->ops->release(p,0);
   } else { Value* result = args->result; result->FUN_00983360(); result->type=0; }
  }
 }
}




