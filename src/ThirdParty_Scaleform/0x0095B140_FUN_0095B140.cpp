// Returns the 16-byte value at +0x98 by copy.
struct Value {
    float x;
    float y;
    float z;
    float w;
    Value() {}
    Value(const Value& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Object {
    int pad[0x98 / 4];
    Value unk98;
    Value FUN_0095B140();
};

// FUNCTION: 0x0095B140
Value Object::FUN_0095B140()
{
    return unk98;
}
