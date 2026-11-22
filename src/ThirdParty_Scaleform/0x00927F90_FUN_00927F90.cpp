namespace GMemory { void __stdcall Free(void*); }
struct FUN_0097B320_t { int refs; void ReleasePair(); };
struct Entry;
struct Ops { void* unk0; void (__fastcall *release)(Entry*, int); };
struct Entry { char pad[8]; Ops* ops; int refs; void FUN_009802B0(); };
struct Value { unsigned char type; unsigned char p1, p2, p3; Entry* entry; int pad8, padC; void FUN_00983360(); Value* FUN_00982C00(void*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct GFxArrayData { Value* data; unsigned size, capacity; void FUN_00924320(unsigned); };
struct Tail { Value* data; unsigned size, capacity; void FUN_00924FF0(const Tail&); };
struct Action { void* unk0; int type; FUN_0097B320_t* ref; Entry* entry; int p10, p14; short p18; char p1a, p1b, p1c, p1d; short p1e; int p20, p24, p28; void (*callback)(); Tail tail; int p3c; };
struct GFxMovieRoot { Action* InsertEmptyAction(int); };
struct Movie { char pad[0xa18]; GFxMovieRoot root; };
Movie* __fastcall FUN_00930D10(void*);
void* __fastcall FUN_0094E570(GFxMovieRoot*, void*, int, const Action*);
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
void __fastcall FUN_00927540(Action*);
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
void FUN_00923640();
struct GFxASCharacter { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual char* f23(); FUN_0097B320_t* FUN_0097DC20(); };
struct GFxEditTextCharacter { struct TextDocumentListener { void FUN_00927F90(int); }; };
__forceinline void ClearEntry(Entry*& entry) {
 if(entry) entry->ops->release(entry,0);
 entry=0;
}
// Queues an onScroller action for the owning text character.
// FUNCTION: 0x00927F90
void GFxEditTextCharacter::TextDocumentListener::FUN_00927F90(int) {
 GFxASCharacter* owner = (GFxASCharacter*)((char*)this - 0xd4);
 char* context = owner->f23();
 Action action;
 action.ref = 0; action.entry = 0;
 action.p10 = 0; action.p14 = 0;
 action.p18 = 0; action.p1a=0; action.p1b=-1; action.p1c=0; action.p1d=0;
 ((void (__thiscall*)(char*, void*, unsigned char))FUN_00980BA0)((char*)&action.p20, 0, 0);
 action.tail.data=0; action.tail.size=0; action.tail.capacity=0;
 action.unk0=0; action.type=0;
 if (action.entry) action.entry->ops->release(action.entry,0);
 action.entry=0; action.p3c=0; action.type=4;
 FUN_0097B320_t* ref=owner->FUN_0097DC20();
 if(ref) ++ref->refs;
 if(action.ref) { FUN_0097B320_t* old=action.ref; if(--old->refs <= 0) { old->ReleasePair(); GMemory::Free(old); } }
 action.ref=ref;
 if(action.entry != 0) action.entry->ops->release(action.entry,0);
 action.entry=0; action.callback=FUN_00923640;
 Movie* movie = FUN_00930D10(context);
 if(!((void* (__thiscall*)(GFxMovieRoot*, int, const Action*))FUN_0094E570)(&movie->root,4,&action)) {
  char* manager=*(char**)(context+0x78);
  GFxArrayData arr={0,0,0};
  Entry* entry=((Entry* (__thiscall*)(unsigned**,const char*,int,unsigned))FUN_00980310)((unsigned**)(manager+0x23c),"onScroller",10,0);
  ++entry->refs;
  Value value; value.type=5; value.entry=entry; ++entry->refs;
  arr.FUN_00924320(1); ((void (__thiscall*)(Value*,const Value*))FUN_00983480)(arr.data,&value);
  if(value.type>=5) value.FUN_00983360();
  if(!--entry->refs) entry->FUN_009802B0();
  Value* v=value.FUN_00982C00(owner);
  unsigned n=arr.size+1; arr.FUN_00924320(n); ((void (__thiscall*)(Value*,const Value*))FUN_00983480)(&arr.data[n-1],v);
  if(value.type>=5) value.FUN_00983360();
  movie=FUN_00930D10(context);
  Action* dest=movie->root.InsertEmptyAction(4);
  dest->type=4; ref=owner->FUN_0097DC20(); if(ref) ++ref->refs;
  FUN_0097B320_t* prev=dest->ref; if(prev && --prev->refs<=0) { prev->ReleasePair(); GMemory::Free(prev); }
  dest->ref=ref; ClearEntry(dest->entry);
  dest->callback=FUN_00923640; dest->tail.FUN_00924FF0(*(Tail*)&arr);
  arr.FUN_00924320(0); if(arr.data) GMemory::Free(arr.data);
 }
 FUN_00927540(&action);
}

