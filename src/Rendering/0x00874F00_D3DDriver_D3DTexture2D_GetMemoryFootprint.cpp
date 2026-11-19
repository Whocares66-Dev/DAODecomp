// Candidate for 0x00874F00 D3DDriver::D3DTexture2D::GetMemoryFootprint.

namespace D3DDriver {
class D3DTexture2D {
public:
    virtual ~D3DTexture2D();
    virtual void GetMemoryFootprint(int* size, int* footprint);
    virtual void BindToStageIfValid(int stage);
    virtual void BindToStage(int stage);
    virtual int vf10();
    virtual int vf14();
    char pad0[4];
    unsigned levels;
    int pad1[0x0e];
    int width;
    int height;
    void* deviceTexture;
    unsigned usage;
    unsigned format;
    int bytesPerPixel;
    int poolOrKind;
};

// The IMemoryFootprint subobject view: this = real object + 4.
class D3DTexture2DMemoryView {
public:
    int vfptr;
    unsigned levels;
    int pad1[0x12];
    unsigned format;
    int bytesPerPixel;
};
}

// FUNCTION: 0x00874F00
void D3DDriver::D3DTexture2D::GetMemoryFootprint(int* size, int* footprint)
{
    *footprint = 0;
    *size = 0x68;
    D3DTexture2DMemoryView* v = reinterpret_cast<D3DTexture2DMemoryView*>(this);
    D3DTexture2D* self = reinterpret_cast<D3DTexture2D*>(reinterpret_cast<char*>(this) - 4);
    int a = self->vf10();
    int b = self->vf14();
    unsigned fmt = v->format;
    if (fmt == 0x31545844 || fmt == 0x32545844 || fmt == 0x33545844 ||
        fmt == 0x34545844 || fmt == 0x35545844 || fmt == 0x32495441) {
        a = a / 4;
        b = b / 4;
    }
    int total = v->bytesPerPixel * b * a;
    *footprint = total;
    if (v->levels == 0) {
        *footprint = (total * 4) / 3;
        return;
    }
    int div = 1;
    int n = v->levels - 1;
    while (n != 0) {
        div = div * 4;
        *footprint = *footprint + (v->bytesPerPixel * b * a) / div;
        --n;
    }
}
