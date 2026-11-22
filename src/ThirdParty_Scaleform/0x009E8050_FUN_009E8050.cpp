namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Point { float x,y; };
struct Segment { int data[4]; };
struct Edge { unsigned* index; float y; int rest[12]; };
struct Array { unsigned size, capacity; Edge** data; };
struct ArrayView { unsigned* data; ArrayView(unsigned* p): data(p) {} };
void FUN_009E4ED0(void*, ArrayView, int);
int FUN_009E37D0(const void*, const void*);
void FUN_009E3970(Array*, int (*)(const void*,const void*), int);
class ScaleformObject {
public:
 char pad0[0x30];
 unsigned n30, c34, p38; Point** points; char pad40[4];
 unsigned n44, c48, p4c; Segment** segments;
 char pad54[0x18];
 unsigned n6c, c70, p74; Edge** edges; char pad7c[4];
 Array sorted;
 unsigned n8c, c90, p94; unsigned** indices;
 char pad9c[0x5c]; float x1,y1,x2,y2,epsx,epsy;
 void FUN_009E6370(Segment*);
 void FUN_009E8050();
};
// Sorts and consolidates coordinates and prepares the edge list.
// FUNCTION: 0x009E8050
void ScaleformObject::FUN_009E8050() {
 FUN_009E4ED0(&n8c, ArrayView(&n30), 0);
 float b;
 float a = x1 < 0 ? -x1 : x1;
 b = x2 < 0 ? -x2 : x2;
 epsx = (b > a ? b : a) * 9.999999747378752e-06;
 a = y1 < 0 ? -y1 : y1;
 b = y2 < 0 ? -y2 : y2;
 epsy = (b > a ? b : a) * 9.999999747378752e-06;
 unsigned out = 0;
 float prev = -1.0000000150474662e+30f;
 for (unsigned i=0; i<n8c; ++i) {
  unsigned idx = indices[i >> 10][i & 1023];
  Point* p = &points[idx >> 10][idx & 1023];
  if (p->y - prev > epsy) {
   indices[out >> 10][out & 1023] = idx;
   prev = p->y; ++out;
  } else p->y = prev;
 }
 if (out < n8c) n8c = out;
 for (unsigned j=0; j<n44; ++j) FUN_009E6370(&segments[j >> 6][j & 63]);
 Array* arr = &sorted;
 unsigned count = n6c;
 arr->size = 0;
 if (count > arr->capacity) {
  if (arr->data) GMemory::Free(arr->data);
  arr->capacity = count + 32;
  arr->data = arr->capacity ? (Edge**)GMemory::Alloc(arr->capacity * 4) : 0;
 }
 arr->size = count;
 for (unsigned k=0; k<n6c; ++k) {
  Edge* e = &edges[k >> 6][k & 63];
  unsigned idx = *e->index;
  e->y = points[idx >> 10][idx & 1023].y;
  sorted.data[k] = e;
 }
 FUN_009E3970(arr, FUN_009E37D0, 0);
}




