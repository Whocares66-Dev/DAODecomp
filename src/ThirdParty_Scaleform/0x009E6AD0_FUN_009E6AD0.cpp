struct Point { float x, y; };
typedef struct {
 unsigned size, capacity, unk8; Point** pages; int unk10;
 void FUN_009E4BD0(unsigned index);
 __forceinline void Add(const Point& p) { unsigned index = size >> 10; if (index >= capacity) FUN_009E4BD0(index); pages[index][size & 0x3ff] = p; ++size; }
} Array;
struct {
 char pad0[0x11c];
 Array array;
 Point last;
 // Appends a point when either component exceeds the stored point.
 // FUNCTION: 0x009E6AD0
 __declspec(noinline) int FUN_009E6AD0(const Point* p) {
  if (p->y > last.y || p->x > last.x) {
   last = *p;
   array.Add(last);
  }
  return array.size - 1;
 }
} instance;



int use(const Point* p) { return instance.FUN_009E6AD0(p); }




