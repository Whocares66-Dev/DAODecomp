#include <math.h>
struct Point { float x,y; };
struct ArrayData { unsigned size, capacity, unk8; Point** pages; };
struct Counter { int unk0, count; };
struct Output { float tolerance; int unk4; ArrayData points; char pad18[0x18]; Counter* counter; };
struct Scale { int unk0; float radius; };
void __fastcall FUN_00947070(ArrayData*, void*, unsigned);
__forceinline void append(Output* out, Point p) {
    ArrayData* a = &out->points;
    unsigned page = a->size >> 8;
    if (page >= a->capacity) ((void (__thiscall *)(ArrayData*, unsigned))FUN_00947070)(a, page);
    a->pages[page][a->size & 255] = p;
    ++a->size;
    ++out->counter->count;
}
// Adds the end cap points for a stroked segment.
// FUNCTION: 0x009CD1F0
void __fastcall FUN_009CD1F0(Scale* self, void*, Output* out, Point* p, Point* q, float length, int mode) {
    float x = 0.0f, y = 0.0f;
    float b;
    float da = (q->y - p->y) / length;
    float a = da * self->radius;
    float db = (p->x - q->x) / length;
    b = db * self->radius;
    if (mode != 2) {

        if (mode == 1) { x = b; y = a; }
        Point v = {p->x - a + x, p->y - b - y}; append(out,v);
        Point w = {p->x + a + x, b + p->y - y}; append(out,w);
        return;
    }
        float angle = (float)atan2(-b, -a);
        double sweep = (float)(angle + 3.1415927410125732) - angle;
        float ratio = (float)(self->radius / (self->radius + out->tolerance * 0.25));
        float step = (float)(2.0 * (float)acos(ratio));
        int count = (int)(sweep / step);
        float increment = sweep / float(count + 1);
        angle += increment;
        Point v = {p->x - a, p->y - b}; append(out,v);
        for (int i = 0; i < count; ++i) {
            Point v = {(float)cos(angle) * self->radius + p->x, (float)sin(angle) * self->radius + p->y};
            append(out,v); angle += increment;
        }
        Point w = {p->x + a, p->y + b}; append(out,w);

}






