struct Value12 { unsigned a, b, c; };
class Sink {
public:
    int pad[3];
    void FUN_009E5FB0(const Value12& value);
};
class Tri {
public:
    int pad0[0x1b4 / 4];
    Sink sink;
    float FUN_009E40D0(unsigned p1, unsigned p2, unsigned p3);
    bool FUN_009E93A0(unsigned p1, unsigned p2, unsigned p3);
};

static __forceinline bool Eq(float a, float b) { return a == b; }
static __forceinline bool Lt(float a, float b) { return a < b; }

// FUNCTION: 0x009E93A0
bool Tri::FUN_009E93A0(unsigned p1, unsigned p2, unsigned p3)
{
    Value12 v;
    v.a = p1 & 0xbfffffff;
    v.b = p2 & 0xbfffffff;
    v.c = p3 & 0xbfffffff;
    float area = FUN_009E40D0(p1, p2, p3);
    float zero = 0.0f;
    if (area != zero) {
        if (area > zero)
            return false;
        sink.FUN_009E5FB0(v);
    }
    return true;
}
