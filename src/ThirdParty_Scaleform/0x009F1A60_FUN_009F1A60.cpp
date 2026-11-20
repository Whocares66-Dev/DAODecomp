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
// FUNCTION: 0x009F1A60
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
