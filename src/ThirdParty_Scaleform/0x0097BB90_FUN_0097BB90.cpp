struct CopyTarget {
    unsigned a, b;
    double c, d, e;
    float f, g, h, i, j, k;
    CopyTarget(const CopyTarget& other);
};
// Copies two integers, three doubles, and six floats from the source.
// FUNCTION: 0x0097BB90
CopyTarget::CopyTarget(const CopyTarget& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e), f(other.f), g(other.g), h(other.h), i(other.i), j(other.j), k(other.k) {}
