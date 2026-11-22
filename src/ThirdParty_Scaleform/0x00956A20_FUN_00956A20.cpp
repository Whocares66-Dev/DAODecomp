namespace GMemory { void __stdcall Free(void*); }
struct FUN_0097B320_t { int refs; void ReleasePair(); };
struct LookupData { int FUN_0094E080(int); };
struct GFxMovieRoot;
struct FUN_0097DC20_t { FUN_0097B320_t* FUN_0097DC20(); };
struct Callback { char pad[8]; void** table; };
struct Action { int unk0; int type; FUN_0097B320_t* volatile pair; Callback* volatile callback; char pad[0x1c]; void (*func)(); };
void FUN_009BDBA0();
struct Viewport { int a[10]; float x,y; int z; };
struct Rect { float p,q,r,s; __forceinline Rect(const Rect& v) : p(v.p), q(v.q), r(v.r), s(v.s) {} };
struct GFxMovieRoot : LookupData {
 char pad0[0x34]; bool dirty; char pad35[3]; Viewport viewport;
 char pad6c[0x14]; int mode; char pad84[4]; Rect rect;
 char pad98[0x980];
 void FUN_0094FB80(); Action* InsertEmptyAction(int);
 void FUN_00956A20(const Viewport&);
};
// Updates the viewport and queues an action when its effective dimensions change.
// FUNCTION: 0x00956A20
void GFxMovieRoot::FUN_00956A20(const Viewport& v) {
 int b=viewport.a[3], a=viewport.a[4], c=viewport.a[5], d=viewport.a[2];
 float x=viewport.x, y=viewport.y;
 dirty=true; viewport=v;
 Rect oldRect=rect;
 FUN_0094FB80();
 if (oldRect.p!=rect.p || oldRect.r!=rect.r || oldRect.q!=rect.q || oldRect.s!=rect.s ||
     (mode==0 && (a!=viewport.a[4] || c!=viewport.a[5] || d!=viewport.a[2] || b!=viewport.a[3] || x!=viewport.x || y!=viewport.y)) ||
     (mode!=2 && (a!=viewport.a[4] || c!=viewport.a[5] || y!=viewport.y))) {
   if (FUN_0094E080(0)) {
     Action* action=((GFxMovieRoot*)((char*)this+0xa18))->InsertEmptyAction(4);
     if (action) {
       FUN_0097DC20_t* target=(FUN_0097DC20_t*)FUN_0094E080(0);
       action->type=4;
       FUN_0097B320_t* pair=target->FUN_0097DC20();
       if(pair) ++pair->refs;
       FUN_0097B320_t* old=action->pair;
       if(old && --old->refs<=0) { old->ReleasePair(); GMemory::Free(old); }
       action->pair=pair;
       Callback* cb=action->callback; if(cb) ((void (__fastcall *)(Callback*,int))cb->table[1])(cb,0);
       action->callback=0; action->func=FUN_009BDBA0;
     }
   }
 }
}






