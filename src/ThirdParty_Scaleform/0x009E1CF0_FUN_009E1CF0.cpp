struct Elem16 { int a, b, c, d; };
class FUN_009E1CF0_Class {
public:
    unsigned count;
    unsigned capacity;
    int unk08;
    Elem16** data;
    void FUN_009E1890(unsigned);
    void FUN_009E1CF0(const Elem16& value);
};
// FUNCTION: 0x009E1CF0
void FUN_009E1CF0_Class::FUN_009E1CF0(const Elem16& value)
{
    unsigned index = count >> 10;
    if (index >= capacity)
        FUN_009E1890(index);
    data[index][count & 0x3ff] = value;
    ++count;
}
