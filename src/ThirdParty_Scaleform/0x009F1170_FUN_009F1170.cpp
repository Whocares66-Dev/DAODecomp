#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct Contour {
    unsigned start;
    unsigned count;
};

struct Point {
    short x, y;
};

template<class T> struct PagedArray {
    unsigned size, pageCount, capacity;
    T** pages;
    unsigned growBy;

    __forceinline T& operator[](unsigned index) const {
        return pages[index >> 6][index & 63];
    }
};

struct ByteArray {
    unsigned size, capacity;
    unsigned char* bytes;

    __forceinline void resize(unsigned count) {
        size = 0;
        if (count > capacity) {
            if (bytes)
                GMemory::Free(bytes);
            capacity = count;
            bytes = count ? static_cast<unsigned char*>(GMemory::Alloc(count)) : 0;
        }
        size = count;
    }

    __forceinline void zero() {
        memset(bytes, 0, size);
    }
};

struct Data {
    unsigned unk0;
    PagedArray<Contour> contours;
    PagedArray<Point> points;
    ByteArray events;
    char pad38[0x2c];
    short minX, minY, maxX, maxY;
    unsigned winding;

    void FUN_009F1170(int axis);
};

// Marks contour extrema and horizontal edges in the selected axis's event array.
// FUNCTION: 0x009F1170
void Data::FUN_009F1170(int axis) {
    int origin = axis == 1 ? minX : minY;
    unsigned span;
    if (axis == 1)
        span = maxX - minX + 1;
    else
        span = maxY - minY + 1;

    events.resize(span);
    events.zero();
    for (unsigned i = 0; i < contours.size; ++i) {
        Contour* contour = &contours[i];
        if (contour->count > 2) {
            events.bytes[0] = 3;
            for (unsigned j = 0; j < contour->count; ++j) {
                _ReadWriteBarrier();
                unsigned start = contour->start;
                Point p = points[start + j];
                Point q = points[start + (j + 1) % contour->count];
                Point r = points[start + (j + 2) % contour->count];

                if (axis == 1) {
                    p.y = p.x;
                    q.y = q.x;
                    p.x = -r.y;
                    r.y = r.x;
                }

                bool marked = false;
                if ((p.y >= q.y && r.y >= q.y) || (p.y <= q.y && r.y <= q.y)) {
                    int offset = q.y - origin;
                    if (p.x <= q.x && q.x <= r.x) {
                        events.bytes[offset] |= (winding == 1 ? 2 : 1);
                        marked = true;
                    }
                    if (p.x >= q.x && q.x >= r.x) {
                        events.bytes[offset] |= (winding == 1 ? 1 : 2);
                        marked = true;
                    }
                }
                if (!marked && p.y == q.y) {
                    int offset = q.y - origin;
                    if (p.x < q.x)
                        events.bytes[offset] |= (winding == 1 ? 2 : 1);
                    if (p.x > q.x)
                        events.bytes[offset] |= (winding == 1 ? 1 : 2);
                }
            }
        }
    }
}
