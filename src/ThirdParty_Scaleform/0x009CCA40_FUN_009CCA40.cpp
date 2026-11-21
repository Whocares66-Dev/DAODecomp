#include <math.h>
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Point { float x, y; };
struct ArrayData { unsigned size, capacity, unk8; Point** pages; unsigned growth; void FUN_00947070(unsigned); };
struct Counter { int unk0, count; };
struct Context { float tolerance; int unk4; ArrayData points; char pad1C[0x14]; Counter* counter; };
struct Params { int unk0; float radius; };
// Appends points along an arc between two offsets.
// FUNCTION: 0x009CCA40
void __fastcall FUN_009CCA40(Params* self, void*, Context* ctx, float x, float y, float x1, float y1, float x2, float y2)
{
    float a = (float)atan2(y1, x1);
    float b = (float)atan2(y2, x2);
    float ratio = (float)(self->radius / (ctx->tolerance * 0.25 + self->radius));
    float step = (float)acos(ratio) * 2.0f;
    ArrayData* arr = &ctx->points;
    Point p;
    p.x = x + x1; p.y = y + y1;
    unsigned page = arr->size >> 8;
    if (page >= arr->capacity) arr->FUN_00947070(page);
    arr->pages[page][arr->size & 255] = p;
    ++arr->size; ++ctx->counter->count;
    if (a > b) b += 6.2831854820251465;
    int n = (int)((b - a) / step);
    step = (b - a) / (n + 1);
    a += step;
    if (n > 0) { int count = n; do {
        p.x = (float)cos(a) * self->radius + x;
        p.y = (float)sin(a) * self->radius + y;
        page = arr->size >> 8;
        if (page >= arr->capacity) arr->FUN_00947070(page);
        arr->pages[page][arr->size & 255] = p;
        ++arr->size; ++ctx->counter->count;
        a += step;
    } while (--count); }
    p.x = x + x2; p.y = y + y2;
    page = arr->size >> 8;
    if (page >= arr->capacity) arr->FUN_00947070(page);
    arr->pages[page][arr->size & 255] = p;
    ++arr->size; ++ctx->counter->count;
}

