#include <string.h>
struct Edge { int x, unk4, delta, area; };
struct Row { unsigned start, count; };
struct Rasterizer {
 int mode, unk4, useTable, unkC; int* table; char pad14[0x1c]; Edge** edges; unsigned rowCount; int unk38; Row* rows; char pad40[0x10]; int minX;
 __forceinline unsigned Alpha(int area) const { int alpha=area>>9;
   if (alpha < 0) alpha = -alpha;
   if (mode == 1) { alpha &= 511; if (alpha > 256) alpha = 512 - alpha; }
   if (alpha > 255) alpha = 255;
   if (useTable) return table[alpha];
 return alpha; }
 void FUN_009E1720(unsigned row, unsigned char* dst, unsigned stride);
};
// Renders a row of coverage values from sorted edges.
// FUNCTION: 0x009E1720
void Rasterizer::FUN_009E1720(unsigned row, unsigned char* dst, unsigned stride) {
 if (row >= rowCount) return;
 unsigned count = rows[row].count;
 Edge** p = edges + rows[row].start;
 int cover = 0;
 while (count) {
  Edge* edge = *p;
  cover += edge->delta;
  int x = edge->x;
  int area = edge->area;
  while (--count) {
   edge = *++p;
   if (edge->x != x) break;
   area += edge->area;
   cover += edge->delta;
  }
  if (area) {
   unsigned alpha = Alpha((cover<<9)-area);
   unsigned char* out=dst+(x-minX)*stride; for(unsigned i=0;i<stride;++i) out[i]=alpha;
   ++x;
  }
  if (count && edge->x > x) {
   unsigned alpha = Alpha(cover<<9);
   if (alpha) memset(dst + (x - minX)*stride, alpha, (edge->x - x)*stride);
  }
 }
}
