struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned size, capacity, unk8;
    Point **pages;
    void FUN_00947070(unsigned);
};
struct Context
{
    char pad[4];
    int count;
};
struct Object
{
    char pad[8];
    ArrayData points;
    char pad18[0x18];
    Context *context;
    void FUN_009D6150(float, float, float, float, float, float);
};
__forceinline void append(ArrayData *a, Point p)
{
    unsigned page = *(volatile unsigned *)&a->size >> 8;
    if (page >= a->capacity)
        a->FUN_00947070(page);
    a->pages[page][a->size & 255] = p;
    ++a->size;
}
__forceinline float magnitude(float v)
{
    return v < 0.0f ? -v : v;
}
// Subdivides or appends a point depending on its distance from the preceding
// segment.
// FUNCTION: 0x009D63C0
void __fastcall FUN_009D63C0(Object *self, void *, float x1, float y1, float x2, float y2)
{
    ArrayData *a = &self->points;
    unsigned i = a->size - 1;
    Point *p = &a->pages[i >> 8][i & 255];
    float d = magnitude((y1 - p->y) * (x2 - x1) - (y2 - y1) * (x1 - p->x));
    if (d < 9.999999747378752e-05)
    {
        Point q = {x2, y2};
        append(a, q);
        ++self->context->count;
    }
    else
    {
        self->FUN_009D6150(p->x, p->y, x1, y1, x2, y2);
    }
}
