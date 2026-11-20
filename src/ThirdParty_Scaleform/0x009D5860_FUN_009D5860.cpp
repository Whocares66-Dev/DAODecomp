struct Point { float x, y; };
struct PointArray {
    char pad0[8];
    unsigned count;
    char padC[8];
    Point** pages;

};
// Computes bounds over the stored points.
// FUNCTION: 0x009D5860
void __fastcall FUN_009D5860(PointArray* self, void*, float* minX, float* minY, float* maxX, float* maxY) {
    *minX = 1.0f; *minY = 1.0f; *maxX = 0.0f; *maxY = 0.0f;
    if (self->count) {
        float x = self->pages[0][0].x;
        *maxX = x; *minX = x;
        float y = self->pages[0][0].y;
        *maxY = y; *minY = y;
        for (unsigned i = 1; i < self->count; ++i) {
            Point* p = &self->pages[i >> 8][i & 255];
            if (p->x < *minX) *minX = p->x;
            if (p->y < *minY) *minY = p->y;
            if (p->x > *maxX) *maxX = p->x;
            if (p->y > *maxY) *maxY = p->y;
        }
    }
}


