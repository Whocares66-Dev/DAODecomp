#include <math.h>

struct Point {
    float x, y;
    unsigned unk8;
};

struct Edge {
    unsigned unk0[15];
};

extern unsigned DAT_00B555A8[];
extern unsigned DAT_00B555AC[];

struct Context {
    int pad0[3];
    Point** points;
    int pad10[9];
    Edge** edges;
    int pad38[7];
    unsigned** indices;

    __forceinline Point GetStart(unsigned id) const {
        unsigned i = id >> 2;
        unsigned p = edges[i >> 6][i & 63].unk0[DAT_00B555A8[id & 3]];
        return points[p >> 6][p & 63];
    }

    __forceinline Point GetEnd(unsigned id) const {
        unsigned i = id >> 2;
        unsigned p = edges[i >> 6][i & 63].unk0[DAT_00B555AC[id & 3]];
        return points[p >> 6][p & 63];
    }

    void FUN_009F1B40(float width, float limit, unsigned a, unsigned b,
                      float* outX, float* outY);
};

__forceinline float Distance(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

__forceinline bool Intersect(float x0, float y0, float x1, float y1,
                             float x2, float y2, float x3, float y3,
                             float* outX, float* outY, float epsilon)
{
    float det = (x1 - x0) * (y3 - y2) - (y1 - y0) * (x3 - x2);
    if (fabsf(det) < epsilon) {
        *outX = x0 * 0.25 + x1 * 0.25 + x2 * 0.25 + x3 * 0.25;
        *outY = y0 * 0.25 + y1 * 0.25 + y2 * 0.25 + y3 * 0.25;
        return false;
    }

    float num = (y0 - y2) * (x3 - x2) - (x0 - x2) * (y3 - y2);
    float t = num / det;
    *outX = x0 + t * (x1 - x0);
    *outY = y0 + t * (y1 - y0);
    return true;
}

__forceinline float Distance(const Point& a, const Point& b)
{
    float dx = b.x - a.x, dy = b.y - a.y;
    return sqrtf(dx * dx + dy * dy);
}

// Intersects two offset edges and limits the distance of the join from the first edge's endpoint.
// FUNCTION: 0x009F1B40
void Context::FUN_009F1B40(float width, float limit, unsigned a, unsigned b,
                           float* outX, float* outY)
{
    Point p0 = GetStart(indices[a >> 6][a & 63]);
    Point p1 = GetEnd(indices[a >> 6][a & 63]);
    Point p2 = GetStart(indices[b >> 6][b & 63]);
    Point p3 = GetEnd(indices[b >> 6][b & 63]);

    float len1 = Distance(p0, p1);
    float len2 = Distance(p2, p3);
    float ox = width * (p1.y - p0.y) / len1;
    float oy = width * (p0.x - p1.x) / len1;
    float ox2 = width * (p3.y - p2.y) / len2;
    float oy2 = width * (p2.x - p3.x) / len2;

    if (Intersect(p0.x + ox, p0.y + oy, p1.x + ox, p1.y + oy,
                  p2.x + ox2, p2.y + oy2, p3.x + ox2, p3.y + oy2,
                  outX, outY, (len1 + len2) * 0.01f)) {
        float d = Distance(*outX, *outY, p1.x, p1.y);
        if (len1 < len2)
            len1 = len2;
        if (limit > len1)
            limit = len1;
        if (d > limit) {
            float f = limit / d;
            *outX = f * (*outX - p1.x) + p1.x;
            *outY = p1.y + (*outY - p1.y) * f;
        }
    } else {
        if (len1 > len2) {
            *outX = p1.x + ox;
            *outY = p1.y + oy;
        } else {
            *outX = p2.x + ox2;
            *outY = p2.y + oy2;
        }
    }
}
