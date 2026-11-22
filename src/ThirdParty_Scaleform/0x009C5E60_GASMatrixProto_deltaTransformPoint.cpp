// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include <stddef.h>
#define GASValue GASFnCallValue
#include "GASFnCall.h"
#undef GASValue
#include "GASObjectInterface.h"
void* FUN_00416D80(unsigned);
void __stdcall FUN_00416DA0(char*, int, int, void (__thiscall *)(void*));
void __fastcall FUN_0091F990(void*);
struct Input { char pad[0x78]; int* unk78; };
struct MatrixValue : GASValue {
 MatrixValue() throw() { type = 0; }
 double& number() { return *reinterpret_cast<double*>(&data0); }
 void FUN_0092FAB0(Input*, GASValue*);
 void FUN_009842C0(Input*, GASValue*);
 void FUN_00984200(void*);
 void* FUN_00983120(Input*);
 void FUN_00983480(const GASValue*);
};
struct GASPointObject { char pad[8]; struct Dispatch { void* a; void (__fastcall *release)(GASPointObject*, int); }* unk8; int padC; char ifaceStorage[sizeof(GASObjectInterface)]; char pad18[0x18]; GASPointObject(Input*) throw(); void FUN_009C6730(int**, GASValue*); void FUN_009C6770(int**, GASValue*); };
struct GMatrix2D { float M[2][3]; };
struct GASMatrixObject { GMatrix2D* FUN_009C4CB0(GMatrix2D*, Input*); };
struct MatrixCall : GASFnCall {
 bool FUN_00982E20(int);
 void FUN_00982E40(const char*, int, int);
 MatrixValue* FUN_00983430(unsigned);
};
class GASMatrixProto { public: static void deltaTransformPoint(GASFnCall*); };
// FUNCTION: 0x009C5E60
void GASMatrixProto::deltaTransformPoint(GASFnCall* call) {
 MatrixCall* fn = static_cast<MatrixCall*>(call);
 if (!fn->FUN_00982E20(15)) { fn->FUN_00982E40("Matrix",0,0); return; }
 if (fn->unk08) {
  GASMatrixObject* self = (GASMatrixObject*)(reinterpret_cast<char*>(fn->unk08) - 16);
  if (self && fn->unk1C > 0) {
   GASPointObject* point = (GASPointObject*)fn->FUN_00983430(0)->FUN_00983120(reinterpret_cast<Input*>(fn->unk18));
   if (point && reinterpret_cast<int (__thiscall ***)(GASObjectInterface*)>(point->ifaceStorage)[0][2](reinterpret_cast<GASObjectInterface*>(point->ifaceStorage)) == 16) {
    GMatrix2D m; self->FUN_009C4CB0(&m, reinterpret_cast<Input*>(fn->unk18));
    MatrixValue input[2]; point->FUN_009C6730(&reinterpret_cast<Input*>(fn->unk18)->unk78, input);
    void* mem = FUN_00416D80(0x30);
    GASPointObject* result = mem ? new(mem) GASPointObject(reinterpret_cast<Input*>(fn->unk18)) : 0;
    MatrixValue output[2];
    MatrixValue temp; temp.type = 3; temp.number() = m.M[0][0]; temp.FUN_0092FAB0(reinterpret_cast<Input*>(fn->unk18), &input[0]);
    { MatrixValue v; v.type=3; v.number()=m.M[0][1]; output[0].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[0].FUN_0092FAB0(reinterpret_cast<Input*>(fn->unk18), &input[1]); output[0].FUN_009842C0(reinterpret_cast<Input*>(fn->unk18), &temp);
    { MatrixValue v; v.type=3; v.number()=m.M[1][0]; temp.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    temp.FUN_0092FAB0(reinterpret_cast<Input*>(fn->unk18), &input[0]);
    { MatrixValue v; v.type=3; v.number()=m.M[1][1]; output[1].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[1].FUN_0092FAB0(reinterpret_cast<Input*>(fn->unk18), &input[1]); output[1].FUN_009842C0(reinterpret_cast<Input*>(fn->unk18), &temp);
    result->FUN_009C6770(&reinterpret_cast<Input*>(fn->unk18)->unk78, output); reinterpret_cast<MatrixValue*>(fn->unk04)->FUN_00984200(result);
    if (temp.type >= 5) temp.FUN_00983360();
    FUN_00416DA0((char*)output, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
    if (result) result->unk8->release(result,0);
    FUN_00416DA0((char*)input, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
   }
  }
 }
}

