template<class T>
__forceinline void Swap(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

struct Triangle {
    unsigned a, b, c;
    Triangle(unsigned a_, unsigned b_, unsigned c_) : a(a_), b(b_), c(c_) {}
};

struct PageTable {
    unsigned count, pageCount, pageCapacity;
    Triangle** pages;
    unsigned growBy;

    void FUN_009EDA30(unsigned page);

    __forceinline void Push(const Triangle& triangle)
    {
        const unsigned used = count;
        if ((used >> 6) >= pageCount)
            FUN_009EDA30(used >> 6);
        pages[used >> 6][count & 63] = triangle;
        ++count;
    }
};

struct Params {
    float a, b, unk8, c, d;
    char pad14[0x20];
    char f34, f35, f36, f37, f38;
};

struct FUN_009EDAA0_Type {
    char pad0[0x10];
    unsigned unk10, unk14;
    char pad18[0x40];
    PageTable triangles;
    unsigned unk6c, unk70, unk74, unk78;

    unsigned Add(float, float, unsigned);
    void FUN_009EDB60(float*, float*, float, Params*, bool);
};

// Constructs edge vertices and triangles for a segment.
// FUNCTION: 0x009EDB60
void FUN_009EDAA0_Type::FUN_009EDB60(float* p, float* q, float length, Params* s, bool reverse)
{
    float a, b, c, d;
    if (reverse) {
        a = s->b;
        b = s->a;
        c = s->d;
        d = s->c;
    } else {
        a = s->a;
        b = s->b;
        c = s->c;
        d = s->d;
    }

    float x = (q[1] - p[1]) / length;
    float y = (p[0] - q[0]) / length;
    unsigned i0, i1 = 0, i2 = 0, i3;
    float ax = a * x, ay = a * y;
    float bx = b * x, by = b * y;
    float cx = c * x, cy = c * y;
    float dx = d * x, dy = d * y;
    x = ((dy - by) + (cy - ay)) * 0.5;
    y = ((ax - cx) + (bx - dx)) * 0.5;

    i0 = 0;
    i3 = 0;
    char left = reverse ? s->f37 : s->f36;
    char right = reverse ? s->f36 : s->f37;
    if (s->f36 || s->f37) {
        i0 = Add(p[0] - ax + x, p[1] - ay + y, -1);
        i1 = s->f38 ? Add(p[0] + bx + x, p[1] + by + y, -1) : i0;
        i2 = left ? Add(p[0] - cx + x, p[1] - cy + y, -1) : i0;
        i3 = right ? Add(p[0] + dx + x, p[1] + dy + y, -1) : i1;
    }

    if (!reverse) {
        unk6c = Add(p[0] - ax, p[1] - ay, unk10);
        unk74 = s->f36 ? Add(p[0] - cx, p[1] - cy, -1) : unk6c;
        unk70 = s->f38 ? Add(p[0] + bx, p[1] + by, unk14) : unk6c;
        unk78 = s->f37 ? Add(p[0] + dx, p[1] + dy, -1) : unk70;
    } else {
        Swap(unk74, unk78);
        Swap(unk6c, unk70);
    }

    if ((s->f36 || s->f37) && (s->f34 || s->f35)) {
        PageTable& out = triangles;
        out.Push(Triangle(i0, i1, unk6c));
        out.Push(Triangle(unk6c, i1, unk70));
    }
    if (left) {
        PageTable& out = triangles;
        out.Push(Triangle(unk6c, unk74, i2));
        out.Push(Triangle(unk6c, i2, i0));
    }
    if (right) {
        PageTable& out = triangles;
        out.Push(Triangle(unk70, i3, unk78));
        out.Push(Triangle(unk70, i1, i3));
    }
}
