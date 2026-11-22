struct TransformNode;
struct TransformNode {
 virtual void v0();
 int unk4;
 struct {
  void (__fastcall *add)(TransformNode*);
  void (__fastcall *release)(TransformNode*, int);
 }* unk8;
};
struct Array { TransformNode** data; int size; };
void FUN_0094F180(TransformNode**, TransformNode**);
// The caller at 0x009527EF copies this one-byte predicate into the second
// argument. Its address is passed in ecx to the comparator at 0x00950B90.
// The predicate's class name is unknown, so retain an anonymous type.
extern struct { bool FUN_00950B90(TransformNode*, TransformNode*); } DAT_00C3FB00;
template<class Predicate> __forceinline bool less(Predicate& compare, TransformNode* a, TransformNode* b) { return compare.FUN_00950B90(a,b); }
__forceinline void swapinline(TransformNode** a, TransformNode** b) {
 if (*a) (*a)->unk8->add(*a);
 TransformNode* t=*a;
 if (*b) (*b)->unk8->add(*b);
 if (*a) (*a)->unk8->release(*a,0);
 *a=*b;
 if (t) t->unk8->add(t);
 if (*b) (*b)->unk8->release(*b,0);
 *b=t;
 if (t) t->unk8->release(t,0);
}
// Sorts an array of node pointers by their transformed bounds.
// FUNCTION: 0x00951CA0 FUN_00951CA0
template<class Predicate> void FUN_00951CA0(Array* a, Predicate compare, int end) {
 if (!end) end=a->size;
 if (end < 2) return;
 int stack[80]; int* top=stack; int start=0; int i,j;
 for (;;) {
  if (end-start > 9) {
   FUN_0094F180(&a->data[start], &a->data[(end-start)/2+start]);
   i=start+1; j=end-1;
   if (less(compare,a->data[j],a->data[i])) FUN_0094F180(&a->data[j],&a->data[i]);
   if (less(compare,a->data[start],a->data[i])) FUN_0094F180(&a->data[start],&a->data[i]);
   if (less(compare,a->data[j],a->data[start])) FUN_0094F180(&a->data[j],&a->data[start]);
   for (;;) {
    do { ++i; } while (less(compare,a->data[i],a->data[start]));
    do { --j; } while (less(compare,a->data[start],a->data[j]));
    if (i>j) break;
    swapinline(&a->data[i],&a->data[j]);
   }
   FUN_0094F180(&a->data[start],&a->data[j]);
   if (j-start>end-i) { top[0]=start; top[1]=j; start=i; }
   else { top[0]=i; top[1]=end; end=j; }
   top+=2;
   continue;
  }
  j=start;
  for (i=start+1; i<end; j=i,++i) {
   while (less(compare,a->data[j+1],a->data[j])) {
    swapinline(&a->data[j+1],&a->data[j]);
    if (j==start) break;
    --j;
   }
  }
  if (top<=stack) break;
  top-=2; start=top[0]; end=top[1];
 }
}

void Instantiate(Array* a, int end) { FUN_00951CA0(a,DAT_00C3FB00,end); }
