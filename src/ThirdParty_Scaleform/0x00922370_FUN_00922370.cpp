struct Inner {
    int pad0[0x11c / 4];
    struct Value* field_11C;
};
struct Value {
    int pad0[0x54 / 4];
    int field_54;
};
class GFxEditTextCharacter {
public:
    int pad0[0x9c / 4];
    Inner* field_0x9C;
    unsigned int vfunction95();
};
// FUNCTION: 0x00922370
unsigned int GFxEditTextCharacter::vfunction95() {
    Value* value = field_0x9C->field_11C;
    if (value != 0)
        return value->field_54;
    return 0xff000000;
}
