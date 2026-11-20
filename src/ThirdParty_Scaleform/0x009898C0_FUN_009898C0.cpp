class Buffer {
public:
    unsigned short* FUN_00984FE0(unsigned unused, unsigned index, unsigned count);
    unsigned short* FUN_009898C0(unsigned unused, unsigned index, unsigned count);
    void FUN_009886C0(unsigned index, unsigned count);
    int pad0[4];
    int pad10[5];
    unsigned short unk24;
};
// FUNCTION: 0x009898C0
unsigned short* Buffer::FUN_009898C0(unsigned unused, unsigned index, unsigned count) {
    if (count == 0)
        return 0;
    unsigned short* result = FUN_00984FE0(unused, index, count);
    ((Buffer*)((char*)this + 0x10))->FUN_009886C0(index, count);
    ++unk24;
    return result;
}
