#include <new>
#include "GASObjectInterface.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct TypeObject;
struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct Object;
struct Value : GASValue { void FUN_00984200(Object*); };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
struct Rect { float x,y,w,h; };
struct Text { bool FUN_009970C0(Rect*, unsigned); };
struct TextField { char pad[0x9c]; Text* text; };
struct RefOps { void* unk0; void (__fastcall *release)(void*, int); };
struct GASRectangleObject { int unk0; unsigned unk4; union { RefOps* unk8; unsigned allocationMarker; }; char pad[0x24]; GASRectangleObject(GASEnvironment*) throw(); };
GASValue* __fastcall FUN_00983430(Args*, void*, unsigned);
double __fastcall FUN_00983A20(GASValue*, void*, GASEnvironment*);
double FUN_00920130(double);
void __fastcall FUN_009A60A0(char*, void*, GASEnvironment*, double*);
class GASTextFieldProto { public: static void getCharBoundaries(Args*); };
// FUNCTION: 0x00924AF0
void GASTextFieldProto::getCharBoundaries(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   unsigned index = (unsigned)((double (__thiscall *)(GASValue*, GASEnvironment*))FUN_00983A20)(((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0), args->env);
   Text* text = field->text;
   __declspec(align(64)) float zero = 0.0f; Rect rect = {0,0,zero + zero,zero + zero};
   if (text->FUN_009970C0(&rect, index)) {
    GASRectangleObject* p = (GASRectangleObject*)GMemory::Alloc(0x30);
    if (p) { p->unk4 = 0x56471e89; p->allocationMarker = 0x9fe1234a; p = new(p) GASRectangleObject(args->env); } else p = 0;
    double d[4]; d[0] = FUN_00920130(rect.x); d[1] = FUN_00920130(rect.y); d[2] = FUN_00920130(rect.w); d[3] = FUN_00920130(rect.h);
    ((void (__thiscall *)(char*, GASEnvironment*, double*))FUN_009A60A0)((char*)p, args->env, d);
    args->result->FUN_00984200((Object*)p);
    if (p) p->unk8->release(p, 0);
   } else { Value* result = args->result; result->FUN_00983360(); result->type = 1; }
  }
 }
}



