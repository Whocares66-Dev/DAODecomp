#include "GFxScale9GridInfo.h"  // verified class header (tools/adopt.py)
struct GFxConstShapeNoStyles;
struct Target { int data[29]; Target(GFxConstShapeNoStyles*); };
extern "C" void FUN_009D43F0();
extern "C" void FUN_009D4EB0();
typedef void (__thiscall *PrepareGrid)(GFxScale9GridInfo*);
typedef GRectF* (__thiscall *TransformBounds)(GFxScale9GridInfo*, GRectF*, const GRectF*);
struct ReleaseTable { void* unk; void (__fastcall *release)(GFxScale9GridInfo*, int); };
struct GFxCharacter { char pad[0x6a]; union { unsigned char flags; struct { unsigned char a:3; unsigned char cached:1; }; }; GFxScale9GridInfo* GetScale9GridInfo(float); bool FUN_0097B2A0(float,float); void FUN_0097B2E0(float,float,bool); };
struct GFxConstShapeNoStyles {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(GRectF*);
 GRectF bounds; char pad[0x18]; unsigned char flags;
 bool FUN_0094ACA0(Target*, GFxScale9GridInfo*, float, float);
 unsigned char PointTestLocal(const float*, bool, GFxCharacter*);
};
// FUNCTION: 0x0094C540
unsigned char GFxConstShapeNoStyles::PointTestLocal(const float* point, bool test, GFxCharacter* character) {
 GFxScale9GridInfo* grid = 0;
 if (character && (character->flags & 1)) { grid = character->GetScale9GridInfo(1.0f); if (grid) reinterpret_cast<PrepareGrid>(FUN_009D43F0)(grid); }
 GRectF r; r.x1=bounds.x1; r.y1=bounds.y1; r.x2=bounds.x2; r.y2=bounds.y2;
 if (!(flags & 0x10)) vf14(&r);
 if (grid) { GRectF temp; GRectF* p=reinterpret_cast<TransformBounds>(FUN_009D4EB0)(grid, &temp, &r); float y=p->y1, x2=p->x2, y2=p->y2; r.x1=p->x1; r.y1=y; r.x2=x2; r.y2=y2; }
 bool outside = !(point[0] <= r.x2 && point[0] >= r.x1 && point[1] <= r.y2 && !(point[1] < r.y1)); if (outside) { if (grid) reinterpret_cast<ReleaseTable*>(grid->unk8)->release(grid, 0); return 0; }
 if (!test) { if (grid) reinterpret_cast<ReleaseTable*>(grid->unk8)->release(grid, 0); return true; }
 if (character && !grid && character->FUN_0097B2A0(point[0],point[1])) return character->cached;
 Target target(this);
 bool result = FUN_0094ACA0(&target,grid,point[0],point[1]);
 if (character) character->FUN_0097B2E0(point[0],point[1],result);
 if (grid) reinterpret_cast<ReleaseTable*>(grid->unk8)->release(grid, 0);
 return result;
}







