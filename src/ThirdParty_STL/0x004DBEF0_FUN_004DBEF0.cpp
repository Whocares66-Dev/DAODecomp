namespace Gff4 { struct Template; }
namespace std {
template<class T> struct vector {
    int pad[4];
    vector& operator=(vector& other);
};
}
struct Gff4::Template {
    int a, b, c;
    volatile int d;
    std::vector<Gff4::Template> values;
};

// Backward-copies Gff4 template records, assigning the embedded vector.
// FUNCTION: 0x004DBEF0
Gff4::Template* FUN_004DBEF0(Gff4::Template* begin, Gff4::Template* end, Gff4::Template* out)
{
    if (begin != end) {
        do {
            --end;
            --out;
            out->a = end->a;
            out->b = end->b;
            out->c = end->c;
            out->d = end->d;
            out->values = end->values;
        } while (end != begin);
        return out;
    }
    return out;
}
