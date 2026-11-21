#include <string.h>
struct Elem16 { int a,b,c,d; };
struct FUN_009E1CF0_Class { unsigned count; int unk18,unk1c; Elem16** blocks; void FUN_009E1CF0(const Elem16&); };
struct FUN_009DD370_Object { unsigned count, capacity; Elem16** data; void Resize(unsigned,int); };
struct Bucket { unsigned start, count; };
struct ScaleformBuffer12 { unsigned count, capacity; Bucket* data; void FUN_009E1BE0(unsigned,unsigned); };
typedef int (__cdecl *Compare)(const void*, const void*);
extern int __cdecl FUN_009E1690(const void*, const void*);
void FUN_009E1900(int**, Compare, int);
struct FUN_009E22D0_Class {
 char pad[0x14]; FUN_009E1CF0_Class items; int unk24; FUN_009DD370_Object sorted; ScaleformBuffer12 buckets; Elem16 bounds; int unk50; int min; int unk58; int max;
 bool FUN_009E22D0();
};
// Builds and sorts buckets of elements by their key.
// FUNCTION: 0x009E22D0
bool FUN_009E22D0_Class::FUN_009E22D0() {
 if (bounds.c | bounds.d) items.FUN_009E1CF0(bounds);
 bounds.a = 0x7fffffff; bounds.b = 0x7fffffff; bounds.c = 0; bounds.d = 0;
 if (!items.count) return false;
 ScaleformBuffer12* buf = &buckets;
 if (!buf->count) {
  sorted.Resize(items.count, 0x100);
  buf->FUN_009E1BE0(max-min+1, 0x10);
  memset(buf->data, 0, buf->count * 8);
  unsigned i;
  for (i=0;i<items.count;++i) ++buckets.data[items.blocks[i>>10][i&1023].b-min].start;
  unsigned sum=0;
  for (i=0;i<buf->count;++i) { unsigned n=buckets.data[i].start; buckets.data[i].start=sum; sum+=n; }
  for (i=0;i<items.count;++i) { Elem16* e=&items.blocks[i>>10][i&1023]; Bucket* b=&buckets.data[e->b-min]; sorted.data[b->start+b->count]=e; ++b->count; }
  for (i=0;i<buf->count;++i) { Bucket* b=&buckets.data[i]; if (b->count) { int* a[2]; a[0]=(int*)(sorted.data+b->start); a[1]=(int*)b->count; FUN_009E1900(a,FUN_009E1690,0); } }
 }
 return true;
}



