namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Entry { char pad[24]; unsigned index; int a,b,c; char rest[20]; };
struct Array { unsigned size, capacity; unsigned* data; };
struct Object {
 char pad0[20]; unsigned count; char pad18[16]; unsigned count2; char pad2c[8]; Entry** pages; char pad38[4]; Array array;
 int FUN_009F33A0(unsigned);
 void FUN_009F3530();
};
void __cdecl FUN_009F23C0(Array*, Object*, unsigned*, int);
// Builds an index array and updates three indices in each entry.
// FUNCTION: 0x009F3530
void Object::FUN_009F3530() {
 unsigned n = count;
 unsigned* p = &count;
 Array* a = &array;
 a->size = 0;
 if (n > a->capacity) {
  if (a->data) GMemory::Free(a->data);
  a->capacity = n;
  a->data = n ? (unsigned*)GMemory::Alloc(n * 4) : 0;
 }
 a->size = n;
 for (unsigned i=0; i<*p; ++i) array.data[i]=i;
 FUN_009F23C0(a,this,p,0);
 for (unsigned j=0; j<count2; ++j) {
  Entry* e = &pages[j >> 6][j & 63];
  unsigned k=e->index;
  e->a=FUN_009F33A0(k);
  e->b=FUN_009F33A0(k+1);
  e->c=FUN_009F33A0(k+2);
 }
}
