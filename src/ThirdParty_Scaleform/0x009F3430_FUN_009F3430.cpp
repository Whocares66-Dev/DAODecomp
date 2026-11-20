struct Entry { unsigned a,b,c; };
struct Data { unsigned a,b; int key; };
struct Array { unsigned count; unsigned pad[2]; Entry** pages; };
struct Object {
 char pad0[12]; Data** pages; char pad10[0x60]; Array array;
 void FUN_009F3430();
};
__forceinline bool less(Data** pages, unsigned a, unsigned b) { return pages[b >> 6][b & 63].key < pages[a >> 6][a & 63].key; }
__forceinline void swap(unsigned &a, unsigned &b) { unsigned t=b; b=a; a=t; }
void __cdecl FUN_009F2E40(Array*, Object*, int);
// Sorts each triple of indices by its associated key.
// FUNCTION: 0x009F3430
void Object::FUN_009F3430() {
 for (unsigned i=0; i<array.count; ++i) {
  Entry* e = &array.pages[i >> 6][i & 63];
  if (less(pages,e->a,e->b)) swap(e->a,e->b);
  if (less(pages,e->b,e->c)) swap(e->b,e->c);
  if (less(pages,e->a,e->b)) swap(e->a,e->b);
 }
 FUN_009F2E40(&array,this,0);
}


