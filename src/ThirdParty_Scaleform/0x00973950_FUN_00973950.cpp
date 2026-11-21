#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
struct Key { unsigned a; unsigned short b; unsigned char c,d; };
struct Entry { int next; Key key; int value; };
struct Table { int count; unsigned mask; Entry entries[1]; };
__forceinline unsigned Hash(const Key& k) { return k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a; }
// Removes a key from a chained hash table.
// FUNCTION: 0x00973950
void __fastcall FUN_00973950(Table** self, void*, const Key* key) {
 Table* t=*self;
 if (!t) return;
 unsigned a=key->a; unsigned b=key->b; unsigned char d=key->d,c=key->c;
 unsigned index=((a>>6)^(unsigned short)b^c^d^a)&t->mask;

 Entry* e=&t->entries[index];
 if(e->next == -2) return;
 if ((Hash(e->key)&t->mask) != index) return;
 unsigned hash=index;
 int prev=-1;
 while ((Hash(e->key)&t->mask) != hash || e->key.a!=a || e->key.b!=(unsigned short)b || e->key.c!=c || e->key.d!=d) {
   prev=index; index=e->next;
   if(index == (unsigned)-1) return;
   e=&t->entries[index];
 }
 if(hash==index) {
   if(e->next!=-1) {
     Entry* src=&t->entries[e->next];
     e->next=-2;
     ((Math::VectorUA4f*)e)->VectorUA4f::VectorUA4f(src);
     e=src;
   }
 } else t->entries[prev].next=e->next;
 e->next=-2;
 --(*self)->count;
}






