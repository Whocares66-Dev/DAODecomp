#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Styles { int a,b,c; };
struct Result { float x1,y1,x2,y2; bool flag; };
struct ScaleformObject { int unk0,unk4; int pad8[3]; Styles styles; signed char state; char pad21[0xb]; int unk2c,unk30; void FUN_00946A30(); void FUN_009475D0(); __forceinline void Next() { signed char v=*(volatile signed char*)&state; if(v==1) return; if(v==2) FUN_00946A30(); else FUN_009475D0(); } ScaleformObject* FUN_00946A50(ScaleformObject*); };
struct Reader { ScaleformObject* data; int count; void FUN_00945840(Result*,bool); __forceinline bool End() const { if(data->state==1) return true; if(!(data->state & 0x80)) return true; return false; } };
struct FUN_00945810_Object { ScaleformObject* data; void GetSize(float*,float*); };
struct Record { int type; float x1,y1,x2,y2; int flag; };
struct GFxConstShapeNoStyles; struct GFxSwfPathData;
template<class A,class B> struct GFxVirtualPathIterator { char pad0[0x10]; ScaleformObject object; char pad44[0x40]; Reader reader; Record record; bool FUN_00948DF0(Record*); __forceinline void Advance(); };
template<> __forceinline void GFxVirtualPathIterator<GFxConstShapeNoStyles,GFxSwfPathData>::Advance() {
 switch(record.type) {
 case 0: case 3:
  if (reader.End()) { record.type=2; return; } goto readSegment;
  readSegment: { Result r; reader.FUN_00945840(&r,false); record.x1=r.x1; record.type=3; record.y1=r.y1; *(bool*)&record.flag=r.flag; record.x2=r.x2; record.y2=r.y2; }
  break;
 case 2:
  if (object.state == 1) { record.type=4; return; }
  if (object.state == 2) object.Next();
  ScaleformObject* obj=&object; _ReadWriteBarrier(); *(volatile int*)&record.type=0; *(volatile int*)&record.x2=((volatile ScaleformObject*)obj)->styles.a; *(volatile int*)&record.y2=((volatile ScaleformObject*)obj)->styles.b; *(volatile int*)&record.flag=((volatile ScaleformObject*)obj)->styles.c;
  { Reader tmp; ScaleformObject* p=((ScaleformObject*)&tmp)->FUN_00946A50(obj); reader=*(Reader*)p; }
  ((FUN_00945810_Object*)&reader)->GetSize(&record.x1,&record.y1);
  break;
 }
}

// Copies the current path record and advances the iterator.
// FUNCTION: 0x00948DF0
bool GFxVirtualPathIterator<GFxConstShapeNoStyles,GFxSwfPathData>::FUN_00948DF0(Record* out) { *out=record; Advance(); return out->type != 4; }



