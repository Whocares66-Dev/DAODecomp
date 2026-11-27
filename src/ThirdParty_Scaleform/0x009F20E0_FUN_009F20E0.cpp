#include <math.h>
struct Point {
  float x, y, z;
};
struct Triangle {
  int pad[3];
  unsigned indices[3];
};
extern int DAT_00B555AC[];
class FUN_009F20E0_Class {
public:
  char pad[12];
  Point **points;
  void FUN_009F20E0(Point *, Triangle *, int, Point *, int);
};
// Clips a segment against an indexed edge and adjusts its endpoint.
// FUNCTION: 0x009F20E0
void FUN_009F20E0_Class::FUN_009F20E0(Point *a, Triangle *tri, int edge,
                                      Point *b, int unused) {
  unsigned i = tri->indices[DAT_00B555AC[edge]];
  Point *p = &points[i >> 6][i & 63];
  i = tri->indices[DAT_00B555AC[edge + 1]];
  Point *q = &points[i >> 6][i & 63];
  volatile float side =
      (p->y - b->y) * (q->x - p->x) - (p->x - b->x) * (q->y - p->y);
  if (!(side < -0.1)) {
    float ax = a->x, ay = a->y;
    volatile float bx = b->x, by = b->y;
    float px = p->x, py = p->y;
    volatile float qx = q->x, qy = q->y;
    double sx = bx - ax, dy = qy - py, sy = by - ay, dx = qx - px;
    float det = dy * sx - dx * sy;
    if (!((float)fabs(det) < (float)(((float)fabs((float)(a->x - b->x)) +
                                      (float)fabs((float)(a->y - b->y)) +
                                      (float)fabs((float)(p->x - q->x)) +
                                      (float)fabs((float)(p->y - q->y))) *
                                     0.01f))) {
      float num = (ay - py) * dx - (ax - px) * dy;
      float t = num / det;
      float x = t * sx + ax, y = t * sy + ay;
      float ny = (a->y - y) * 0.25 + y;
      b->x = x + (a->x - x) * 0.25;
      b->y = ny;
    }
  }
}
