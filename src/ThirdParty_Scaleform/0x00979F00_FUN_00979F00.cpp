struct Value12 { int a, b, c; };
class FUN_00979F00_Class {
public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12** blocks;
    void FUN_00979670(unsigned);
    void FUN_00979F00(const Value12& value);
};
// FUNCTION: 0x00979F00
void FUN_00979F00_Class::FUN_00979F00(const Value12& value) {
    unsigned slot = index >> 8;
    if (slot >= capacity)
        FUN_00979670(slot);
    Value12* dest = blocks[slot] + (index & 0xff);
    *dest = value;
    ++index;
}
