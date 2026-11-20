struct Value12 { int a, b, c; };
class FUN_009E5FB0_Class {
public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12** blocks;
    void FUN_009E4CB0(unsigned);
    void FUN_009E5FB0(const Value12& value);
};
// FUNCTION: 0x009E5FB0
void FUN_009E5FB0_Class::FUN_009E5FB0(const Value12& value) {
    unsigned slot = index >> 10;
    if (slot >= capacity)
        FUN_009E4CB0(slot);
    Value12* dest = blocks[slot] + (index & 0x3ff);
    *dest = value;
    ++index;
}
