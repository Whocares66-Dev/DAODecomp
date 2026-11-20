struct Obj {
    int pad0[4];
    int* link;
    unsigned short a, b, c, d, e;
    unsigned int f;
    unsigned int g;
    unsigned char h;
    unsigned short i;
    void Finish(int* other);
    Obj* CopyFrom(const Obj& other);
};
// FUNCTION: 0x009A0710
Obj* Obj::CopyFrom(const Obj& other) {
    a = other.a; b = other.b; c = other.c; d = other.d; e = other.e;
    f = other.f; h = other.h; g = other.g; i = other.i;
    Finish(other.link);
    return this;
}
