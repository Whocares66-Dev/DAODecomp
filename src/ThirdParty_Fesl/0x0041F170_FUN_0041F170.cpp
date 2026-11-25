// Copies the two ints at +0x18 and +0x1C to the out parameters.
struct Object {
    int pad[6];
    int unk18;
    int unk1C;
    void FUN_0041F170(int* a, int* b);
};

// FUNCTION: 0x0041F170
void Object::FUN_0041F170(int* a, int* b)
{
    *a = unk18;
    *b = unk1C;
}
