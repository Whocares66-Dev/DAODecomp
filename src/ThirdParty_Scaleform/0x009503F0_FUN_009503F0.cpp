float FUN_00920110(float);
struct Event { int type; unsigned char flags; char pad[3]; union { float x; int key; }; union { float y; int byteval; }; union { float wheel; unsigned code; }; int button; unsigned index; };
struct GFxMovieRoot;
struct RefTable; struct Handler { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual int Handle(GFxMovieRoot*, Event*); int unk4; RefTable* ref; };
struct RefTable { void* unk0; void (__fastcall *Release)(Handler*, int); };
struct Dispatch { virtual void f0(); virtual void f1(); virtual void f2(); virtual Handler* Find(int); };
struct ScaleformObject { void FUN_009B3CD0(int, unsigned char); void FUN_009B3D10(int,unsigned char,unsigned char); void FUN_009B3D60(int,unsigned char,unsigned char); };
struct GFxMovieRoot {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39(); virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44(); virtual void f45(); virtual bool f46();
 char pad4[12]; Dispatch dispatch; char pad14[0x5c]; float sx,sy,ox,oy; char pad80[0x78];
 struct { void FUN_0094DBF0(unsigned,const float*); void FUN_0094DC30(unsigned,float*,unsigned short,unsigned char); void FUN_0094DC90(unsigned,float*,int); void FUN_0094DE70(unsigned short,unsigned char,unsigned char); void FUN_0094DE90(unsigned short,unsigned char,unsigned char); void FUN_0094DEB0(unsigned); char pad[0x8c0]; } queue;
 unsigned count; char pad9bc[0x14]; ScaleformObject* state;
 void FUN_0094EAB0(bool); int FUN_009D64C0(Event*); int FUN_009503F0(Event*);
};
// Dispatches input events to the movie's input queue.
// FUNCTION: 0x009503F0
int GFxMovieRoot::FUN_009503F0(Event* e) {
 if (!f46() && e->type != 8) return 0;
 if (state && e->flags) { state->FUN_009B3CD0(0x90,(e->flags >> 4)&1); state->FUN_009B3CD0(0x14,(e->flags >> 3)&1); state->FUN_009B3CD0(0x91,(e->flags >> 5)&1); }
 int type=e->type;
 if (type==8) { FUN_0094EAB0(true); return 1; }
 float p[2]; p[0]=FUN_00920110(sx*e->x+ox); p[1]=FUN_00920110(sy*e->y+oy);
 switch(type) {
 case 1: if(e->index<count) { queue.FUN_0094DBF0(e->index,p); return 3; } break;
 case 3: if(e->index<count) { queue.FUN_0094DC30(e->index,p,1<<e->button,0x80); return 3; } break;
 case 2: if(e->index<count) { queue.FUN_0094DC30(e->index,p,1<<e->button,0); return 3; } break;
 case 4: if(e->index<count) { queue.FUN_0094DC90(e->index,p,(int)e->wheel); return 3; } break;
 case 5: if(state) state->FUN_009B3D10(e->key,(unsigned char)e->byteval,e->flags); queue.FUN_0094DE70((unsigned short)e->key,(unsigned char)e->byteval,e->flags); if(e->code>=32 && e->code!=127) queue.FUN_0094DEB0(e->code); return 3;
 case 6: if(state) state->FUN_009B3D60(e->key,(unsigned char)e->byteval,e->flags); queue.FUN_0094DE90((unsigned short)e->key,(unsigned char)e->byteval,e->flags); return 3;

 case 13: queue.FUN_0094DEB0(e->key); return 3;
 case 14: { Handler* h=dispatch.Find(26); if(h) { int r=h->Handle(this,e); h->ref->Release(h,0); return r; } return FUN_009D64C0(e); }
 case 9: FUN_0094EAB0(false); break;
 }
 return 0;
}


