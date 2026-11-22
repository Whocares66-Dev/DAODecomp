struct Elem { int val, b, c; };
struct Page { int h0, h1; Elem e[64]; };
struct Table { int u0, u1, u2; Page** pages; };
struct Idx3 { unsigned a, b, c; };

struct Cmp3 {
    Table* t;
    bool operator()(const Idx3& x, const Idx3& y) const;
};

#define V(t, i) ((t)->pages[(i) >> 6]->e[(i) & 0x3f].val)

// Orders index triples by the values they select from a paged table.
// Comparator implementation.
bool Cmp3::operator()(const Idx3& x, const Idx3& y) const
{
    int xa = V(t, x.a);
    int xb = V(t, x.b);
    int ya = V(t, y.a);
    int yb = V(t, y.b);
    if (xa != ya)
        return xa < ya;
    if (xb != yb)
        return xb < yb;
    return V(t, x.c) < V(t, y.c);
}

struct Array { unsigned size; int unk4,unk8; Idx3** pages; __forceinline Idx3& At(unsigned i) { return pages[i >> 6][i & 63]; } };
struct Range { int start, end; };
static __forceinline Idx3& At(Array* a, unsigned i) { return a->At(i); }
static __forceinline void Swap(Idx3& a, Idx3& b) { Idx3 t = a; a = b; b = t; }
// Sorts a paged array using the supplied comparator.
// FUNCTION: 0x009F2E40
void FUN_009F2E40(Array* a, Cmp3 cmp, int end) {
    if (!end) end = a->size;
    if (end < 2) return;
    Range stack[40];
    Range* top = stack;
    int start = 0;
    for (;;) {
        int i = start;
        if (end-i > 9) {
            int mid = (end-i)/2 + i;
            Swap(At(a,i), At(a,mid));
            ++i;
            int hi = end-1;
            if (cmp(At(a,hi), At(a,i))) Swap(At(a,hi), At(a,i));
            if (cmp(At(a,start), At(a,i))) Swap(At(a,start), At(a,i));
            if (cmp(At(a,hi), At(a,start))) Swap(At(a,hi), At(a,start));
            for (;;) {
                do { ++i; } while (cmp(At(a,i), At(a,start)));
                do { --hi; } while (cmp(At(a,start), At(a,hi)));
                if (i > hi) break;
                Swap(At(a,i), At(a,hi));
            }
            Swap(At(a,start), At(a,hi));
            if (hi-start > end-i) {
                top->start = start; top->end = hi; start = i;
            } else {
                top->start = i; top->end = end; end = hi;
            }
            ++top;
            continue;
        }
        int j = start;
        for (++i; i < end; j = i, ++i) {
            while (cmp(At(a,j+1), At(a,j))) {
                Swap(At(a,j+1), At(a,j));
                if (j == start) break;
                --j;
            }
        }
        if (top <= stack) break;
        --top; start = top->start; end = top->end;
    }
}
