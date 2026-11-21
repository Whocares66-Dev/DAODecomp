#include <d3d9.h>

void* operator_new(unsigned int size);

namespace D3DDriver {

class D3DGraphicsDriver;
class D3DTexture2D {
    char pad0[0x68];
public:
    void SetFormat(int format);
    D3DTexture2D(IDirect3DTexture9* tex, int width, int height, int levels, unsigned flags,
                 int d3dFormat, unsigned elementSize, int pool, D3DGraphicsDriver* driver);
};

class D3DGraphicsDriver {
public:
    static const unsigned s_poolToD3D[4];
    static const unsigned s_formatToD3D[42];
    static const unsigned s_formatElementSize[42];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual D3DTexture2D* CreateTexture2D(int width, int height, int levels, unsigned usage, int formatIndex, int pool);
    int pad0[(0x100 - 4) / 4];
    IDirect3DDevice9* device;
};

}

__forceinline unsigned ConvertUsage(unsigned f)
{
    unsigned a = f & 1;
    a = a << 1;
    a = a | (f & 4);
    a = a << 6;
    a = a | (f & 2);
    a = a << 1;
    a = a << 1;
    return a | ((f >> 3) & 1);
}

// FUNCTION: 0x00868FB0
D3DDriver::D3DTexture2D* D3DDriver::D3DGraphicsDriver::CreateTexture2D(int width, int height, int levels, unsigned usage, int formatIndex, int pool)
{
    unsigned inputUsage = usage;
    unsigned flags = ConvertUsage(inputUsage);
    flags &= 0xfffffdff;
    int d3dPool = s_poolToD3D[pool];
    inputUsage &= 8;
    if (inputUsage) { d3dPool = 0; pool = 0; }
    if (d3dPool == 0 && inputUsage == 0) flags |= 0x200;
    int d3dFormat = s_formatToD3D[formatIndex];
    device->CreateTexture(width, height, levels, flags, (D3DFORMAT)d3dFormat, (D3DPOOL)d3dPool, (IDirect3DTexture9**)&usage, 0);
    if (usage == 0) {
        return 0;
    }
    unsigned elementSize = s_formatElementSize[formatIndex];
    D3DTexture2D* result = new D3DTexture2D((IDirect3DTexture9*)usage, width, height, levels, flags, d3dFormat, elementSize, pool, this);
    result->SetFormat(formatIndex);
    return result;
}



