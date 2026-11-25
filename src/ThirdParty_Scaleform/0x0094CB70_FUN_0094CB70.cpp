// Returns the 16-byte value at +0x4c by copy.
struct Value {
    float x;
    float y;
    float z;
    float w;
    Value() {}
    Value(const Value& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Object {
    int pad[0x4c / 4];
    Value unk4C;
    Value FUN_0094CB70();
};

// FUNCTION: 0x0094CB70
Value Object::FUN_0094CB70()
{
    return unk4C;
}
