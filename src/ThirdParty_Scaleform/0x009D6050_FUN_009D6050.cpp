struct Point { float x, y; };
struct ArrayData { unsigned size, capacity, unk8; Point** pages; };
struct Count { int unk0, count; };
struct Object { int pad0[2]; ArrayData array; int pad18[6]; Count* count; };
void __fastcall FUN_00947070(ArrayData*, void*, unsigned);
void __fastcall FUN_009D5FB0(Object*, void*, int, int, int);
// Appends a pair of coordinates after forwarding the first three arguments.
// FUNCTION: 0x009D6050
void __fastcall FUN_009D6050(Object* self, void*, int a, int b, int c, float x, float y) {
    ((void (__thiscall *)(Object*, int, int, int))FUN_009D5FB0)(self,a,b,c);
    Point p = {x,y};
    ArrayData* arr = &self->array;
    unsigned page = arr->size >> 8;
    if (page >= arr->capacity) ((void (__thiscall *)(ArrayData*, unsigned))FUN_00947070)(arr, page);
    arr->pages[page][arr->size & 255] = p;
    ++arr->size;
    ++self->count->count;
}
