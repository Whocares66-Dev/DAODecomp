// Candidate for 0x009D5D20 FUN_009D5D20. Check: python tools/daocheck.py <this file>

// Widens the four running extremes (min x, min y, max x, max y) over a run of
// 2D points: `count` points from index `start` in a table of 256-point pages,
// 8 bytes (two floats) per point.
struct PointPageTable { char unk0[0x14]; char** pages; };
struct PointRun { PointPageTable* table; unsigned count; unsigned start; };

// FUNCTION: 0x009D5D20
void FUN_009D5D20(PointRun* run, float* minX, float* minY, float* maxX, float* maxY)
{
    for (unsigned i = 0; i < run->count; ++i) {
        unsigned idx = run->start + i;
        char* page = run->table->pages[idx >> 8];
        float* pt = (float*)(page + (idx & 0xff) * 8);
        if (pt[0] < *minX) {
            *minX = pt[0];
        }
        if (pt[1] < *minY) {
            *minY = pt[1];
        }
        if (pt[0] > *maxX) {
            *maxX = pt[0];
        }
        if (pt[1] > *maxY) {
            *maxY = pt[1];
        }
    }
}
