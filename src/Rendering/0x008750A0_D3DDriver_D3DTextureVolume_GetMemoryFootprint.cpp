namespace D3DDriver {
class D3DTextureVolume {
public:
    void GetMemoryFootprint(unsigned int* size, int* footprint);
private:
    int unk0;
    int unk4;
    int pad8[(0x38 - 8) / 4];
public:
    int depth;
    int width;
    int height;
    int unk44;
    int unk48;
    int format;
};
}

// FUNCTION: 0x008750A0
void D3DDriver::D3DTextureVolume::GetMemoryFootprint(unsigned int* size, int* footprint)
{
    *footprint = 0;
    *size = 0x54;
    int d = depth;
    int w = width;
    int h = height;
    *footprint = format * h * w * d;
    if (unk4 == 0) {
        *footprint = (*footprint * 8) / 7;
        return;
    }
    int div = 1;
    for (int i = unk4 - 1; i != 0; --i) {
        div = div * 8;
        int last = (format * h * w * d) / div;
        *footprint = *footprint + last;
    }
}
