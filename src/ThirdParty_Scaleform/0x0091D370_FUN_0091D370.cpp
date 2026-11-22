#include "GFxStream.h"  // verified class header (tools/adopt.py)
class GLock { public: void Lock(); void Unlock(); char pad[0x14]; };
class GWaitCondition { public: void NotifyAll(); char pad[0x48]; };
class ArrayData { public: void FUN_004172D0(unsigned); char pad[12]; };
// These entry points are not yet declared by the shared stream header.
extern int FUN_00916130();
extern void FUN_00915E80();
extern void __fastcall FUN_00916890(GFxStream*);
class Object;
class FUN_009173F0_owner { public: void FUN_009173F0(int); };
class FUN_0091C8D0_owner { public: char pad[0x24]; FUN_009173F0_owner* unk24; void FUN_0091C8D0(); };
class Object { public: char pad[0x30]; GFxStream stream; char pad70[0x270-0x70]; unsigned unk270; char pad274[0x2e4-0x274]; unsigned unk2e4; char pad2e8[8]; unsigned unk2f0[6]; unsigned unk308; char pad30c[4]; GFxStream* unk310; void FUN_00918270(void**, int*); void FUN_0091E970(); };
extern void FUN_00910540(GFxStream*, const char*, ...);
extern void FUN_00918060(GFxStream*, const char*, ...);
extern void __fastcall FUN_00916750(GFxStream*, void*, const float*);
typedef void (__stdcall *Loader)(Object*, int*);
extern Loader PTR_NoOp_8_00c16db0[];
extern Loader DAT_00c15f64[];
extern char DAT_00b49100[], DAT_00b49168[];
class Waiter { public: char pad[0x20]; void* unk20; unsigned unk24; char pad28[4]; float unk2c[4]; float unk3c; unsigned unk40; char pad44[0x30]; int unk74; volatile char unk78; char pad79[3]; int unk7c; char pad80[0x1c]; GWaitCondition condition; GLock lock; ArrayData arrf8, arr104; void FUN_00917260(int,int); bool FUN_00918D40(Object*,bool); void FUN_0091D370(Object*,FUN_0091C8D0_owner*); };
// Reads and dispatches tags from the stream until loading finishes or stops.
// FUNCTION: 0x0091D370
void Waiter::FUN_0091D370(Object* obj, FUN_0091C8D0_owner* callback) {
 GFxStream* stream = obj->unk310;
 if (!stream) stream = &obj->stream;
 lock.Lock(); arrf8.FUN_004172D0(unk40); arr104.FUN_004172D0(unk40); lock.Unlock();
 ((void (__thiscall *)(GFxStream*, const float*))FUN_00916750)(stream, unk2c);
 FUN_00910540(stream, "Note: SWF Frame Rate = %f, Frames = %d\n", (double)unk3c, unk40);
 unk7c=0; int total=0; bool notify=false; int limit=unk24/30; if(limit<0x2000) limit=0x2000;
 while((unsigned)stream->unk30-(unsigned)stream->unk2C+(unsigned)stream->unk28 < obj->unk270) {
  if(unk78) { obj->FUN_0091E970(); if(callback) { if(callback->unk24) callback->unk24->FUN_009173F0(3); } else FUN_00917260(unk74,3); return; }
  int values[4]; unsigned tag=((int (__thiscall *)(GFxStream*, int*))FUN_00916130)(stream, values); total+=values[2];
  if(notify && (unk74==1 || total>limit || values[2]>0x2000)) { condition.NotifyAll(); notify=false; total=0; }
  obj->FUN_00918270(&unk20, values);
  if(tag!=1) { Loader fn=0; if(tag<0x55) fn=PTR_NoOp_8_00c16db0[tag]; else if(tag-1000<=5) fn=DAT_00c15f64[tag]; if(fn) fn(obj,values); else { FUN_00910540(stream,"*** no tag loader for type %d\n",tag); ((void (__thiscall *)(GFxStream*))FUN_00916890)(stream); } }
  ((void (__thiscall *)(GFxStream*))FUN_00915E80)(stream); ++unk7c;
  if(tag==1) { if(!FUN_00918D40(obj,false)) return; notify=true; FUN_00910540(stream,DAT_00b49168); if(callback) callback->FUN_0091C8D0(); }
  else if(tag==0 && (unsigned)stream->unk30-(unsigned)stream->unk2C+(unsigned)stream->unk28 != obj->unk270) { FUN_00918060(stream,DAT_00b49100); break; }
 }
 if(obj->unk2f0[obj->unk2e4*3]>0) goto success; if(obj->unk2e4==0 && obj->unk308>0) goto success; FUN_00917260(unk74,2); return; success: FUN_00918D40(obj,true); if(callback) callback->FUN_0091C8D0();
}


