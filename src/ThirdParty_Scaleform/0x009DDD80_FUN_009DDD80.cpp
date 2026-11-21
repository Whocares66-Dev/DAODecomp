namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Source;
struct Context;
struct Record {
 int a,b,c,d,e,f;
 __forceinline void SetPair(int x, int y) { a=x; b=y; }
 __forceinline void SetQuad(int x,int y,int z,int w) { c=x; d=y; e=z; f=w; }
 __forceinline Record& operator=(const Record& r) { SetPair(r.a,r.b); SetQuad(r.c,r.d,r.e,r.f); return *this; }
};
struct TaggedRecord { Record record; unsigned index; };
struct Item { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(int, unsigned, Record*, void*); };
struct Entry { Item* item; int a,b,c; unsigned count; };
struct Context { int a,b; unsigned count; char padC[0x10]; unsigned recordCount; char pad20[8]; TaggedRecord** records; int pad2C; unsigned size,capacity; Record* output; Entry entries[32]; void* unk2BC; int pad2C0[2]; int unk2C8,unk2CC,unk2D0; bool FUN_009DC960(Source*, unsigned); };
// Collects matching records for each active entry and submits them.
// FUNCTION: 0x009DDD80
void __fastcall FUN_009DDD80(Context* self, void*, Source* source) {
 unsigned index=0;
 if (self->count > 0) {
 Entry* entry=self->entries;
 do {
  if (entry->count) {
   if (self->FUN_009DC960(source, index)) {
    unsigned count=entry->count;
    self->size=0;
    if (count > self->capacity) {
     if (self->output) GMemory::Free(self->output);
     self->capacity=count+32;
     self->output=self->capacity ? (Record*)GMemory::Alloc(self->capacity*24) : 0;
    }
    unsigned& outputSize=self->size; outputSize=count;
    unsigned n=0;
    for (unsigned i=0; i<self->recordCount; ++i) {
     TaggedRecord* r=&self->records[i>>6][i&63];
     if (r->index==index && n<self->size) self->output[n++]=r->record;
    }
    entry->item->f4(0,n,self->output,self->unk2BC ? (char*)self->unk2BC+16 : 0);
   }
   entry->count=0;
  }
 ++index; ++entry;
 } while (index < self->count);
 }
 unsigned& remaining=self->recordCount; remaining=0;
 self->unk2C8=0; self->unk2CC=0; self->unk2D0=0;
}

