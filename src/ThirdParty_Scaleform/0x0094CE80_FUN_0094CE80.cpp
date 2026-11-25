// Returns the 16-byte value at +0x78 by copy.
struct Value {
    float x;
    float y;
    float z;
    float w;
    Value() {}
    Value(const Value& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Object {
    int pad[0x78 / 4];
    Value unk78;
    Value FUN_0094CE80();
};

// FUNCTION: 0x0094CE80
Value Object::FUN_0094CE80()
{
    return unk78;
}
