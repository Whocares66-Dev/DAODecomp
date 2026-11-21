#include <windows.h>
struct FUN_009DFC50_Type { void FUN_009DFC50(unsigned int); };
struct Pair { int a,b; }; struct Quad { int a,b,c,d; }; struct Entry { Pair p; Quad q; unsigned key; __forceinline Entry& operator=(const Entry& x) { p=x.p; q=x.q; key=x.key; return *this; } };
struct Item { virtual void Release(int); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(void*); long refs; };
struct Slot { Item* item; int a,b,c,d; };
struct FUN_009E0030_Type {
 char pad0[0x1c]; unsigned count; char pad20[8]; Entry** entries; char pad2c[0x10]; Slot slots[1]; char pad50[0x72c-0x50]; FUN_009DFC50_Type table;
 void FUN_009E0030(unsigned key, bool release);
};
// Removes entries for a key and optionally releases its associated object.
// FUNCTION: 0x009E0030
void FUN_009E0030_Type::FUN_009E0030(unsigned key, bool release) {
 table.FUN_009DFC50(key);
 unsigned dst=0;
 for(unsigned i=0; i<count; ++i) {
  if(entries[i>>6][i&63].key != key) {
   Entry* out = &entries[dst>>6][dst&63]; ++dst; Entry* in = &entries[i>>6][i&63]; int b=in->p.b; int a=in->p.a; out->p.a=a; out->p.b=b; int f=in->q.d; int e=in->q.c; int c=in->q.a; int d=in->q.b; out->q.a=c; out->q.b=d; out->q.c=e; out->q.d=f; out->key = in->key;

  }
 }
 slots[key].d=0;
 if(release) {
  slots[key].item->f10(&slots[key].a);
  Item* p=slots[key].item;
  if(InterlockedExchangeAdd(&p->refs,-1)-1==0 && p) p->Release(1);
  slots[key].item=0;
 }
}








