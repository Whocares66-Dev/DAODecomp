#include "D3DDriver/D3DPixelShader.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class GraphicsDriver {
public:
    bool ExtractMeshData(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
};
}

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    D3DPixelShader* CreatePixelShaderFromSource(const std::wstring& a, const std::wstring& b, const std::wstring& c);
};
}

namespace GraphicsStructures {
class Array {
public:
    class Inner {
    public:
        int unk0, unk4, unk8;
        void* operator=(void* src);
    };
    Inner* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int capacity);
    void* PushBack(void* value);
};
}

// From src/Rendering/0x00868150_Graphics_GraphicsDriver_ExtractMeshData.cpp
// FUNCTION: 0x00868150
bool Graphics::GraphicsDriver::ExtractMeshData(int a0, int a1, int a2, int a3, int a4, int a5, int a6)
{
    return false;
}

// From src/Rendering/0x00868AB0_D3DDriver_D3DGraphicsDriver_CreatePixelShaderFromSource.cpp
// FUNCTION: 0x00868AB0
D3DDriver::D3DPixelShader* D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromSource(const std::wstring& a, const std::wstring& b, const std::wstring& c)
{
    if (device != 0) {
        return new D3DPixelShader(a, b, c, device, this);
    }
    return 0;
}

// From src/Rendering/0x0086B220_GraphicsStructures_Array_PushBack.cpp
// FUNCTION: 0x0086B220
void* GraphicsStructures::Array::PushBack(void* value) {
    if (size == capacity) {
        unsigned int cap = capacity;
        double d;
        if (cap != 0) {
            float f = (float)cap;
            d = f * 1.414f;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Inner* p = data + size;
    size = size + 1;
    return p->operator=(value);
}
