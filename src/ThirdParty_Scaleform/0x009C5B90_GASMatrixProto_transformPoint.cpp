// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#define GASValue GASObjectInterfaceValue
#include "GASObjectInterface.h"
#undef GASValue
#include "GRefCountBaseImpl.h"
#include <new>
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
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
bool __fastcall FUN_00982E20(GASFnCall*, void*, int);
void __fastcall FUN_00982E40(GASFnCall*, void*, const char*, int, int);
Value* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
class GASMatrixProto { public: static void transformPoint(GASFnCall*); };
// FUNCTION: 0x009C5B90
void GASMatrixProto::transformPoint(GASFnCall* fn) {
 if (!((bool (__thiscall *)(GASFnCall*, int))FUN_00982E20)(fn, 15)) { ((void (__thiscall *)(GASFnCall*, const char*, int, int))FUN_00982E40)(fn, "Matrix",0,0); return; }
 if (((char*)fn->unk08)) {
  GASMatrixObject* self = (GASMatrixObject*)(((char*)fn->unk08) - 16);
  if (self && fn->unk1C > 0) {
   GASPointObject* point = (GASPointObject*)((Value* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(fn, 0)->FUN_00983120(((Input*)fn->unk18));
   if (point && ((int (__thiscall *)(GASObjectInterface*))(*(void***)&point->iface)[2])((GASObjectInterface*)&point->iface) == 16) {
    GMatrix2D m; self->FUN_009C4CB0(&m, ((Input*)fn->unk18));
    Value input[2]; point->FUN_009C6730(&((Input*)fn->unk18)->unk78, input);
    void* mem = FUN_00416D80(0x30);
    GASPointObject* result = mem ? new(mem) GASPointObject(((Input*)fn->unk18)) : 0;
    Value output[2];
    Value x; x.SetNumber(m.M[0][0]); x.FUN_0092FAB0(((Input*)fn->unk18), &input[0]);
    Value y; y.SetNumber(m.M[0][1]); y.FUN_0092FAB0(((Input*)fn->unk18), &input[1]);
    { Value v; v.SetNumber(m.M[0][2]); output[0].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[0].FUN_009842C0(((Input*)fn->unk18), &x); output[0].FUN_009842C0(((Input*)fn->unk18), &y);
    { Value v; v.SetNumber(m.M[1][0]); x.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    x.FUN_0092FAB0(((Input*)fn->unk18), &input[0]);
    { Value v; v.SetNumber(m.M[1][1]); y.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    y.FUN_0092FAB0(((Input*)fn->unk18), &input[1]);
    { Value v; v.SetNumber(m.M[1][2]); output[1].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[1].FUN_009842C0(((Input*)fn->unk18), &x); output[1].FUN_009842C0(((Input*)fn->unk18), &y);
    result->FUN_009C6770(&((Input*)fn->unk18)->unk78, output); ((Value*)fn->unk04)->FUN_00984200(result);
    if (y.type >= 5) y.FUN_00983360();
    if (x.type >= 5) x.FUN_00983360();
    FUN_00416DA0((char*)output, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
    if (result) result->unk8->release((GASObjectInterface::Data*)result,0);
    FUN_00416DA0((char*)input, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
   }
  }
 }
}
