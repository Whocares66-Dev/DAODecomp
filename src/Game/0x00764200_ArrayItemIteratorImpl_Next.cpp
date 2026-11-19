class ArrayItemIteratorImpl {
public:
    char pad0[0x14];
    int unk14;
    void Next();
};
// FUNCTION: 0x00764200
void ArrayItemIteratorImpl::Next()
{
    unk14 += 1;
}
