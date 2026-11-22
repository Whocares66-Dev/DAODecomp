#include "GFxScale9GridInfo.h"  // verified class header (tools/adopt.py)
struct GFxCharacter { char pad[0x6a]; unsigned char flags; GFxScale9GridInfo* GetScale9GridInfo(float); };
struct Rect { float x1,y1,x2,y2; __forceinline bool Contains(const float* p) const { if(!(p[0] <= x2) || !(p[0] >= x1) || !(p[1] <= y2) || !(p[1] >= y1)) return false; return true; } };
extern "C" void FUN_009D43F0();
extern "C" void FUN_009D4EB0();
typedef void (__thiscall *PrepareGrid)(GFxScale9GridInfo*);
typedef Rect* (__thiscall *TransformBounds)(GFxScale9GridInfo*, Rect*, const Rect*);
struct FUN_00945FA0_Param1;
void FUN_00945FA0(FUN_00945FA0_Param1*, GFxScale9GridInfo*);
struct ScaleformSettings00947160 { int data[20]; };
ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160*);
struct Wrapper { int data[20]; void FUN_009D5810(float); char FUN_009D5DC0(float,float,bool); };
void __fastcall FUN_009D5830(void*);
struct Owner_0095BB00 { char data[0x20]; char flag; char pad[3]; void FUN_0095BB00(Wrapper*); };
struct FUN_009D0C90 { void Dispose(); };
struct BoundsInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(Rect*); };
struct GFxMorphCharacterDef { char pad0[0x10]; BoundsInterface bounds; Rect rect; char pad24[0x18]; unsigned char flags; char pad3d[0x93]; Owner_0095BB00* items; unsigned count; char FUN_0095C3E0(float*, bool, GFxCharacter*); };
// Tests a point against the morph bounds and shape geometry.
// FUNCTION: 0x0095C3E0
char GFxMorphCharacterDef::FUN_0095C3E0(float* point, bool shape, GFxCharacter* character) {
 GFxScale9GridInfo* grid = 0;
 if (character && (character->flags & 1)) { grid = character->GetScale9GridInfo(1.0f); if (grid) reinterpret_cast<PrepareGrid>(FUN_009D43F0)(grid); }
 Rect r; r.x1 = rect.x1; r.y1 = rect.y1; r.x2 = rect.x2; r.y2 = rect.y2;
 if (!(flags & 0x10)) bounds.f5(&r);
 if (grid) { Rect tmp; Rect* p = reinterpret_cast<TransformBounds>(FUN_009D4EB0)(grid, &tmp, &r); float y=p->y1, x2=p->x2, y2=p->y2; r.x1=p->x1; r.y1=y; r.x2=x2; r.y2=y2; }
 if (!r.Contains(point)) { if(grid) ((void (__fastcall *)(GFxScale9GridInfo*,int))reinterpret_cast<void**>(grid->unk8)[1])(grid,0); return false; } {
  if (!shape) { if(grid) ((void (__fastcall *)(GFxScale9GridInfo*, int))reinterpret_cast<void**>(grid->unk8)[1])(grid, 0); return true; }
  Wrapper wrapper; FUN_00947160((ScaleformSettings00947160*)&wrapper); wrapper.FUN_009D5810(10.0f);
  for (unsigned i=0; i<count; ++i) { if (items[i].flag) { if(grid) FUN_00945FA0((FUN_00945FA0_Param1*)&wrapper, grid); if(wrapper.FUN_009D5DC0(point[0],point[1],false)) { ((FUN_009D0C90*)((char*)&wrapper+0x1c))->Dispose(); ((FUN_009D0C90*)((char*)&wrapper+8))->Dispose(); if(grid) ((void (__fastcall *)(GFxScale9GridInfo*,int))reinterpret_cast<void**>(grid->unk8)[1])(grid,0); return true; } FUN_009D5830(&wrapper); } else items[i].FUN_0095BB00(&wrapper); }
  if(grid) FUN_00945FA0((FUN_00945FA0_Param1*)&wrapper,grid);
  char result=wrapper.FUN_009D5DC0(point[0],point[1],false); ((FUN_009D0C90*)((char*)&wrapper+0x1c))->Dispose(); ((FUN_009D0C90*)((char*)&wrapper+8))->Dispose(); if(grid) ((void (__fastcall *)(GFxScale9GridInfo*,int))reinterpret_cast<void**>(grid->unk8)[1])(grid,0); return result;
 }
 if(grid) ((void (__fastcall *)(GFxScale9GridInfo*,int))reinterpret_cast<void**>(grid->unk8)[1])(grid,0); return false;
}


