namespace Gff4 {
struct ValueBlock {
    int pad0[6];
    int base;   // +0x18
};

struct Vector4 {
    float x, y, z, w;
    Vector4(const Vector4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

class ValueRef {
public:
    ValueBlock* block;  // +0
    int unk4;           // +4
    int offset;         // +8
    Vector4 ReadVector4();
};
}

// FUNCTION: 0x00456B90
namespace Gff4 {
Vector4 ValueRef::ReadVector4() {
    return *(Vector4*)((char*)block + block->base + offset);
}
}
