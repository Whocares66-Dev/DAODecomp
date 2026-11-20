struct Inner {
    void FUN_00980E00(int* value, int zero);
};

struct Object {
    void FUN_00983360();
    char type;
    char pad[3];
    Inner inner;
    void FUN_00983F10(int* value);
};

// Initializes the embedded object after invoking the base initializer.
// FUNCTION: 0x00983F10
void Object::FUN_00983F10(int* value) {
    FUN_00983360();
    type = 0x0c;
    inner.FUN_00980E00(value, 0);
}
