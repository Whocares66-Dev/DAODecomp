namespace D3DDriver {
class D3DTextureCubeMap {
public:
    virtual void vf00();
    virtual void GetMemoryFootprint(int* a, int* b);
    unsigned levels;          // +0x04 (this is the IMemoryFootprint subobject)
    int pad0[12];             // +0x08
    unsigned edgeLength;      // +0x38
    int pad1;                 // +0x3C
    unsigned usage;           // +0x40
    unsigned format;          // +0x44
    int bytesPerPixel;        // +0x48
};
}

// FUNCTION: 0x00874FE0
void D3DDriver::D3DTextureCubeMap::GetMemoryFootprint(int* a, int* b)
{
    *b = 0;
    *a = 0x54;
    int e = (int)edgeLength;
    if (format == 0x31545844 || format == 0x32545844 || format == 0x33545844 ||
        format == 0x34545844 || format == 0x35545844 || format == 0x32495441) {
        e = e / 4;
    }
    int s = bytesPerPixel * e * e * 6;
    *b = s;
    if (levels == 0) {
        *b = (s * 4) / 3;
        return;
    }
    int n = (int)levels - 1;
    int div = 1;
    if (n != 0) {
        do {
            div *= 4;
            *b = *b + (bytesPerPixel * e * e * 6) / div;
        } while (--n != 0);
    }
}
