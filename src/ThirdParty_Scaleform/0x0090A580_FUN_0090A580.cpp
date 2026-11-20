struct ScaleformBuffer {
    int* data;
};

struct ScaleformObject {
    int pad00[6];
    ScaleformBuffer* buffer;
};

// FUNCTION: 0x0090A580
void FUN_0090A580(ScaleformObject* object)
{
    ScaleformBuffer* buffer = object->buffer;
    volatile int* base = (volatile int*)buffer;
    base[0] = (int)(base + 6);
    base[1] = 0x1000;
}
