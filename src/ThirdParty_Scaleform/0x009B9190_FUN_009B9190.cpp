class GASObject {
public:
    unsigned char FUN_00982F20(int value);
};

class GASBooleanObject {
public:
    char pad0[0x30];
    unsigned char value;
    void vfunction2(int value, GASObject* object);
};

// Sets the stored boolean from a GASObject conversion.
// FUNCTION: 0x009B9190
void GASBooleanObject::vfunction2(int value, GASObject* object) {
    this->value = object->FUN_00982F20(value);
}
