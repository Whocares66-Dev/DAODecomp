struct Gff4 {
    void SwapMatrix4x4f();
    static void SwapMatrix4x4fArray(void* data, int count);
};

// FUNCTION: 0x004D3390
void Gff4::SwapMatrix4x4fArray(void* data, int count)
{
    if (count > 0) {
        Gff4* p = (Gff4*)data;
        do {
            p->SwapMatrix4x4f();
            p = (Gff4*)((char*)p + 0x40);
            --count;
        } while (count != 0);
    }
}
