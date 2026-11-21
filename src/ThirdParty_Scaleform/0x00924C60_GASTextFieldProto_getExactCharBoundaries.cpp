#include <new>
#include "GASObjectInterface.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct Object;
struct Value { unsigned char type; void FUN_00983360(); void FUN_00984200(Object*); };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
struct Rect { float x1,y1,x2,y2; Rect(float x, float y, float w, float h): x1(x), y1(y), x2(x+w), y2(y+h) {} };
struct GASValue2 { double FUN_00983A20(GASEnvironment*); };
GASValue2* __fastcall FUN_00983430(Args*, void*, unsigned);
double FUN_00920130(double);
struct Text { bool FUN_009972C0(Rect*, unsigned); };
struct TextField { char pad[0x9c]; Text* text; };
struct RefOps { void* unk0; void (__fastcall *release)(void*, int); };
class GASRectangleObject { public: int unk0; unsigned unk4; RefOps* unk8; GASRectangleObject(GASEnvironment*) throw(); void FUN_009A60A0(GASEnvironment*, double*); };
class GASTextFieldProto { public: static void getExactCharBoundaries(Args*); };
// FUNCTION: 0x00924C60
void GASTextFieldProto::getExactCharBoundaries(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   unsigned index = (unsigned)((GASValue2* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   Text* text = field->text;
   __declspec(align(64)) double unused;
   Rect rect(0.0f,0.0f,0.0f,0.0f);
   if (text->FUN_009972C0(&rect, index)) {
    GASRectangleObject* p = (GASRectangleObject*)GMemory::Alloc(0x30);
    if (p) { p->unk4 = 0x56471e89; p->unk8 = (RefOps*)0x9fe1234a; p = new(p) GASRectangleObject(args->env); } else p = 0;
    double r[4];
    r[0]=FUN_00920130(rect.x1); r[1]=FUN_00920130(rect.y1); r[2]=FUN_00920130(rect.x2); r[3]=FUN_00920130(rect.y2);
    p->FUN_009A60A0(args->env,r);
    args->result->FUN_00984200((Object*)p);
    if (p) p->unk8->release(p,0);
   } else { Value* result=args->result; result->FUN_00983360(); result->type=1; }
  }
 }
}

