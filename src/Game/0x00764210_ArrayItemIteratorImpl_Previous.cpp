class ArrayItemIteratorImpl {
public:
    char pad0[0x14];
    int unk14;
    void Previous();
};
// FUNCTION: 0x00764210
void ArrayItemIteratorImpl::Previous()
{
    unk14 -= 1;
}
