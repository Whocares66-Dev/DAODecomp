// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
#include <new>
void* FUN_00416D80(unsigned);
void __stdcall FUN_00416DA0(char*, int, int, void (__thiscall *)(void*));
void __fastcall FUN_0091F990(void*);
struct Input { char pad[0x78]; int* unk78; };
#pragma pack(push,4)
struct Value {
 unsigned char type; double value; int pad;
 Value() throw() : type(0) {}
 void FUN_00983360();
 void FUN_0092FAB0(Input*, Value*);
 void FUN_009842C0(Input*, Value*);
 void FUN_00984200(void*);
 Value* FUN_00983430(unsigned);
 void* FUN_00983120(Input*);
 void FUN_00983480(const Value*);
 void SetNumber(float x) { type = 3; value = x; }
};
#pragma pack(pop)
struct GASPointObject { char pad[8]; GASObjectInterface::Data::VTable* unk8; int padC; int iface; char pad14[0x1c]; GASPointObject(Input*) throw(); void FUN_009C6730(int**, Value*); void FUN_009C6770(int**, Value*); };
struct GMatrix2D { float M[2][3]; };
struct GASMatrixObject { GMatrix2D* FUN_009C4CB0(GMatrix2D*, Input*); };
struct GASFnCall { int unk0; Value* result; char* object; int pad[3]; Input* env; int nargs; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); Value* FUN_00983430(unsigned); };
class GASMatrixProto { public: static void transformPoint(GASFnCall*); };
// FUNCTION: 0x009C5B90
void GASMatrixProto::transformPoint(GASFnCall* fn) {
 if (!fn->FUN_00982E20(15)) { fn->FUN_00982E40("Matrix",0,0); return; }
 if (fn->object) {
  GASMatrixObject* self = (GASMatrixObject*)(fn->object - 16);
  if (self && fn->nargs > 0) {
   GASPointObject* point = (GASPointObject*)fn->FUN_00983430(0)->FUN_00983120(fn->env);
   if (point && ((int (__thiscall *)(GASObjectInterface*))(*(void***)&point->iface)[2])((GASObjectInterface*)&point->iface) == 16) {
    GMatrix2D m; self->FUN_009C4CB0(&m, fn->env);
    Value input[2]; point->FUN_009C6730(&fn->env->unk78, input);
    void* mem = FUN_00416D80(0x30);
    GASPointObject* result = mem ? new(mem) GASPointObject(fn->env) : 0;
    Value output[2];
    Value x; x.SetNumber(m.M[0][0]); x.FUN_0092FAB0(fn->env, &input[0]);
    Value y; y.SetNumber(m.M[0][1]); y.FUN_0092FAB0(fn->env, &input[1]);
    { Value v; v.SetNumber(m.M[0][2]); output[0].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[0].FUN_009842C0(fn->env, &x); output[0].FUN_009842C0(fn->env, &y);
    { Value v; v.SetNumber(m.M[1][0]); x.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    x.FUN_0092FAB0(fn->env, &input[0]);
    { Value v; v.SetNumber(m.M[1][1]); y.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    y.FUN_0092FAB0(fn->env, &input[1]);
    { Value v; v.SetNumber(m.M[1][2]); output[1].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[1].FUN_009842C0(fn->env, &x); output[1].FUN_009842C0(fn->env, &y);
    result->FUN_009C6770(&fn->env->unk78, output); fn->result->FUN_00984200(result);
    if (y.type >= 5) y.FUN_00983360();
    if (x.type >= 5) x.FUN_00983360();
    FUN_00416DA0((char*)output, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
    if (result) result->unk8->release((GASObjectInterface::Data*)result,0);
    FUN_00416DA0((char*)input, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
   }
  }
 }
}
