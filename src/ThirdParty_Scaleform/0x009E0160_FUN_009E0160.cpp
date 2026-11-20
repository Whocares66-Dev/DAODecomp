class GFx_PagedPairArray {
public:
    void* entries;
    int FUN_009DECC0(int index);
    void* FUN_009E0160(int index);
};

// FUNCTION: 0x009E0160
void* GFx_PagedPairArray::FUN_009E0160(int index)
{
    int result = FUN_009DECC0(index);
    if (result >= 0) {
        void* item = (char*)entries + result * 20 + 12;
        if (item)
            return (char*)item + 12;
    }
    return 0;
}
