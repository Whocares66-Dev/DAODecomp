class Buffer {
    char pad0[0x24];
    unsigned short unk24;
public:
    void FUN_00985D80(int, const void*, unsigned);
    void FUN_00985DD0(int, const wchar_t*, int);
};

// Trims a trailing segment at the last null before appending and increments the revision.
// FUNCTION: 0x00985DD0
void Buffer::FUN_00985DD0(int a, const wchar_t* source, int count)
{
    if (count != -1) {
        for (int i = count - 1; i >= 0; --i) {
            if (source[i] == 0) {
                count = i;
                break;
            }
        }
    }
    FUN_00985D80(a, source, count);
    ++unk24;
}
