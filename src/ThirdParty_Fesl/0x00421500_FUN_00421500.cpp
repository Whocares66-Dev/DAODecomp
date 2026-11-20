struct FESLBuffer {
    void* first;
    int pad4;
    void* begin;
    void* end;
    int stride;
    FESLBuffer(int* param_1);
};

// Constructs a linked free list over the supplied buffer.
// FUNCTION: 0x00421500
FESLBuffer::FESLBuffer(int* param_1)
{
    int value = *param_1;
    unsigned* p = (unsigned*)((value + 3) & 0xfffffffc);
    first = p;
    unsigned* limit = (unsigned*)(value + 0x364);
    while (p < limit) {
        *p = (unsigned)(p + 7);
        p += 7;
    }
    *p = 0;
    begin = (void*)value;
    end = (void*)(value + 0x380);
    stride = 0x1c;
}


