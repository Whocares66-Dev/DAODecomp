#include <string.h>
#include <math.h>

class GFxUnnamedState {
public:
    char pad0[0x4];
    int unk4;
    char pad1[0x10];
    int unk18;
    char pad2[0x30];
    int unk4C;
    char pad3[0x8];
    int unk58;
    void FUN_009F0EF0();
};

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}

struct PageTable {
    int unk0;
    int count;
    unsigned int capacity;
    void** pages;
    int growBy;

    void FUN_009F1100(unsigned int index);
};

// Allocates a 0x100-byte page at slot `index`, growing the page pointer table first if needed.

// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): 0 bytes differ; sole reference problem is called member at 0x009F1100, whose address-library name is empty, so no truthful C++ member name can satisfy the checker. NAME: 0x009F1100 <empty> cannot be right because the target has no address-library name; assigning FUN_009F1100 produces a name mismatch.
struct FUN_009F13B0 {
    unsigned position;
    unsigned capacity;
    int unk8;
    unsigned** pages;

    void FUN_009F1100(unsigned index);
    void Set(unsigned* value);
};

// Forwards a value into a paged buffer, growing it when the page index reaches capacity.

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

struct FUN_009F22F0_owner {
    unsigned count;
    int unk4;
    int unk8;
    unsigned** entries;
    void FUN_009F22F0(unsigned index);
};

// Shifts paged entries down after an index and reduces the count.

struct FUN_009F2750_Data
{
    int count;
    int unk4;
    int unk8;
    int** pages;
};

// Reverses the entries in the paged array.

// Binary search (lower bound) over an index array into a chunked table of 12-byte entries, keyed by (a, b).
struct Entry { unsigned a; unsigned b; unsigned c; };
struct Table { int unk0; int unk4; int unk8; Entry** chunks; };
struct IndexArray { int count; int unk4; unsigned* data; };
struct Key { unsigned a; unsigned b; };

static __forceinline bool KeyLess(const Entry& e, const Key& k)
{
    if (e.a != k.a)
        return e.a < k.a;
    return e.b < k.b;
}

struct Vertex { float x,y; unsigned data; };
float FUN_009F19C0(const float*, const float*, const float*);
// Insets a triangle and collapses degenerate triangles.

// From src/ThirdParty_Scaleform/0x009F0EF0_FUN_009F0EF0.cpp
// FUNCTION: 0x009F0EF0
void GFxUnnamedState::FUN_009F0EF0()
{
    unk4 = 0;
    unk18 = 0;
    unk4C = 0;
    unk58 = 0;
}

// From src/ThirdParty_Scaleform/0x009F1100_FUN_009F1100.cpp
// FUNCTION: 0x009F1100
void PageTable::FUN_009F1100(unsigned int index)
{
    if (index >= capacity) {
        unsigned int newCap = growBy + capacity;
        void** newPages = (void**)GMemory::Alloc(newCap * sizeof(void*));
        if (pages) {
            memcpy(newPages, pages, count * 4);
            if (pages)
                GMemory::Free(pages);
        }
        capacity += growBy;
        pages = newPages;
    }
    pages[index] = GMemory::Alloc(0x100);
    count++;
}

// From src/ThirdParty_Scaleform/0x009F13B0_FUN_009F13B0.cpp
// FUNCTION: 0x009F13B0
void FUN_009F13B0::Set(unsigned* value)
{
    unsigned index = position >> 6;
    if (index >= capacity) {
        FUN_009F1100(index);
    }
    pages[index][position & 0x3f] = *value;
    ++position;
}

// From src/ThirdParty_Scaleform/0x009F19C0_FUN_009F19C0.cpp
// FUNCTION: 0x009F19C0
float FUN_009F19C0(const float* pa, const float* pb, const float* pc)
{
    float ax = pa[0];
    float ay = pa[1];
    float dx = pb[0] - ax;
    float dy = pb[1] - ay;
    float t;
    if (dx == 0.0f && dy == 0.0f)
        t = 0.0f;
    else
        t = ((pc[0] - ax) * dx + (pc[1] - ay) * dy) / (dx * dx + dy * dy);
    return t;
}

// From src/ThirdParty_Scaleform/0x009F1B40_FUN_009F1B40.cpp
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

// From src/ThirdParty_Scaleform/0x009F22F0_FUN_009F22F0.cpp
// FUNCTION: 0x009F22F0
void FUN_009F22F0_owner::FUN_009F22F0(unsigned index) {
    if (count != 0) {
        unsigned next = index + 1;
        if (next < count) {
            index = next - 1;
            do {
                entries[index >> 6][index & 0x3f] = entries[next >> 6][next & 0x3f];
                ++next;
                ++index;
            } while (next < count);
        }
        --count;
    }
}

// From src/ThirdParty_Scaleform/0x009F2750_FUN_009F2750.cpp
// FUNCTION: 0x009F2750
void FUN_009F2750(FUN_009F2750_Data* data)
{
    unsigned right = data->count - 1;
    unsigned left = 0;
    if ((int)right > 0) {
        do {
            int* pRight = (int*)((char*)data->pages[right >> 6] + (right & 0x3f) * 4);
            int* pLeft = (int*)((char*)data->pages[left >> 6] + (left & 0x3f) * 4);
            int value = *pLeft;
            *pLeft = *pRight;
            *pRight = value;
            left++;
            right--;
        } while ((int)left < (int)right);
    }
}

// From src/ThirdParty_Scaleform/0x009F27A0_FUN_009F27A0.cpp
// FUNCTION: 0x009F27A0
int FUN_009F27A0(IndexArray* idx, Key* key, int unused, Table* table)
{
    int lo = 0;
    int n = idx->count;
    while (n > 0) {
        int half = n >> 1;
        unsigned i = idx->data[lo + half];
        if (KeyLess(table->chunks[i >> 6][i & 0x3f], *key)) {
            lo = lo + half + 1;
            n = n - half - 1;
        } else {
            n = half;
        }
    }
    return lo;
}

// From src/ThirdParty_Scaleform/0x009F2830_FUN_009F2830.cpp
// FUNCTION: 0x009F2830
bool FUN_009F2830(float* a, float* b, float* c, float amount, float epsilon)
{
    bool result = true;
    __declspec(align(8)) double dx1 = b[0]-a[0];
    float x1 = (float)dx1;
    double dy1 = b[1]-a[1];
    float y1 = (float)dy1;
    float l1 = (float)sqrt(x1*x1+y1*y1);
    double dx2 = c[0]-b[0];
    float x2 = (float)dx2;
    double dy2 = c[1]-b[1];
    float y2 = (float)dy2;
    float l2 = (float)sqrt(x2*x2+y2*y2);
    double dx3 = a[0]-c[0];
    float x3 = (float)dx3;
    double dy3 = a[1]-c[1];
    float y3 = (float)dy3;
    float l3 = (float)sqrt(x3*x3+y3*y3);
    float s = (float)((l1+l2+l3)*0.5);
    float radius = (float)sqrt(((s-l1)*(s-l2)*(s-l3))/s);
    if (radius < 0.01) {
        float t = FUN_009F19C0(a,b,c);
        if (t > 0.0f && t < 1.0f) {
            *(Vertex*)b=*(Vertex*)c;
            *(Vertex*)a=*(Vertex*)b;
        } else {
            t=FUN_009F19C0(b,c,a);
            if (t > 0.0f && t < 1.0f) {
                *(Vertex*)c=*(Vertex*)a;
                *(Vertex*)b=*(Vertex*)c;
            } else {
                *(Vertex*)a=*(Vertex*)b;
                *(Vertex*)c=*(Vertex*)a;
            }
        }
        return false;
    }
    if (amount < -radius) { amount = -radius; result = false; }
    float ox1 = (float)(dy1*amount/l1), oy1 = (float)(dx1*amount/l1);
    float ox2 = (float)(dy2*amount/l2), oy2 = (float)(dx2*amount/l2);
    float ox3 = (float)(dy3*amount/l3), oy3 = (float)(dx3*amount/l3);
    struct { float a1,b1,b2,c2,c3,a3; } px,py;
    px.a1=a[0]+ox1; py.a1=a[1]-oy1; px.b1=b[0]+ox1; py.b1=b[1]-oy1;
    px.b2=b[0]+ox2; py.b2=b[1]-oy2; px.c2=c[0]+ox2; py.c2=c[1]-oy2;
    px.c3=c[0]+ox3; py.c3=c[1]-oy3; px.a3=a[0]+ox3; py.a3=a[1]-oy3;
    double vx3=px.a3-px.c3, vy1=py.b1-py.a1, vy3=py.a3-py.c3, vx1=px.b1-px.a1;
    float det=(float)(vy1*vx3-vx1*vy3);
    if ((float)fabs(det) < epsilon) {
        a[0]=(float)(px.a3*0.25+px.c3*0.25+px.a1*0.25+px.b1*0.25);
        a[1]=(float)(py.a3*0.25+py.c3*0.25+py.a1*0.25+py.b1*0.25);
    } else {
        float t=(float)((float)((py.c3-py.a1)*vx1-(px.c3-px.a1)*vy1)/det);
        a[0]=(float)(px.c3+t*vx3); a[1]=(float)(py.c3+t*vy3);
    }
    double vy2=py.c2-py.b2, vx2=px.c2-px.b2;
    float det2=(float)(vy2*vx1-vx2*vy1);
    if ((float)fabs(det2) < epsilon) {
        b[0]=(float)(px.b1*0.25+px.a1*0.25+px.b2*0.25+px.c2*0.25);
        b[1]=(float)(py.b1*0.25+py.a1*0.25+py.b2*0.25+py.c2*0.25);
    } else {
        float t=(float)((float)((py.a1-py.b2)*vx2-(px.a1-px.b2)*vy2)/det2);
        b[0]=(float)(px.a1+t*vx1); b[1]=(float)(py.a1+t*vy1);
    }
    float det3=(float)(vx2*vy3-vy2*vx3);
    if ((float)fabs(det3) < epsilon) {
        c[0]=(float)(px.c2*0.25+px.b2*0.25+px.c3*0.25+px.a3*0.25);
        c[1]=(float)(py.c2*0.25+py.b2*0.25+py.c3*0.25+py.a3*0.25);
    } else {
        float t=(float)((float)((py.b2-py.c3)*vx3-(px.b2-px.c3)*vy3)/det3);
        c[0]=(float)(px.b2+t*vx2); c[1]=(float)(py.b2+t*vy2);
    }
    return result;
}
