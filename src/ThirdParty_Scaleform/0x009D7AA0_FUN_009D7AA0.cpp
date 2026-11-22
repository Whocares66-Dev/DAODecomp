struct Item { unsigned short a,b; unsigned c; };
struct Array { int size; int unk4,unk8; Item** blocks; };
__forceinline Item& at(Array* a, unsigned i) { return a->blocks[i >> 6][i & 63]; }
__forceinline void swap(Item& a, Item& b) { Item t=a; a=b; b=t; }
// Sorts the segmented array using the supplied comparison function.
// FUNCTION: 0x009D7AA0
void FUN_009D7AA0(Array* a, bool (__cdecl *less)(Item*, Item*), int end) {
 if (!end) end = a->size;
 if ((int)end < 2) return;
 int stack[80]; int* top=stack; int start=0; int i,j;
 sort_range:
  if ((int)(end-start)>9) {
   int mid=(int)(end-start)/2+start;
   swap(at(a,start),at(a,mid));
   i=start+1; j=end-1;
   if (less(&at(a, j), &at(a, i))) { swap(at(a, j), at(a, i)); }
   if (less(&at(a, start), &at(a, i))) { swap(at(a, start), at(a, i)); }
   if (less(&at(a, j), &at(a, start))) { swap(at(a, j), at(a, start)); }
   for (;;) {
    do { ++i; } while (less(&at(a, i), &at(a, start)));
    do { --j; } while (less(&at(a, start), &at(a, j)));
    if (i>j) break;
    swap(at(a, i), at(a, j));
   }
   swap(at(a, start), at(a, j));
   if ((int)(j-start)>(int)(end-i)) { top[0]=start; top[1]=j; start=i; }
   else { top[0]=i; top[1]=end; end=j; }
   top+=2; goto sort_range;
  }
  j=start;
  for (i=start+1; (int)i<(int)end; ++i) {
   while (less(&at(a, j+1), &at(a, j))) {
    swap(at(a, j+1), at(a, j));
    if (j==start) break;
    --j;
   }
   j=i;
  }
  if (top<=stack) return;
  top-=2; start=top[0]; end=top[1];
 goto sort_range;
}

