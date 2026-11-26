
namespace D3DDriver {
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);
int GetFormatDepthBits(int format);
class D3DBatch {
    public:
        char pad0[0x64];
        unsigned primitiveCount;   // +0x64
        unsigned primitiveType;    // +0x68

        void SetElementCount(unsigned count);
    };
}

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
};
}

namespace D3DDriver {
class D3DBatchIndex {
public:
    void DrawRange(int* stateCache, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
};

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    int stateCache;
    void DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10);
};
}

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class Array {
public:
    void SetCapacity(unsigned int n);
    void PushBack(Math::Vector4f* value);
private:
    Math::Vector4f* data;
    unsigned int size;
    unsigned int capacity;
};
}

// From src/Rendering/0x008680E0_D3DDriver_GetPrimitiveCount.cpp
// FUNCTION: 0x008680E0
unsigned D3DDriver::GetPrimitiveCount(unsigned count, unsigned primitiveType)
{
    switch (primitiveType) {
    case 4:
        return count / 3;
    case 5:
    case 6:
        return count - 2;
    case 2:
        return count >> 1;
    case 3:
        return count - 1;
    case 1:
        return count;
    default:
        return 0;
    }
}

// From src/Rendering/0x00868140_Graphics_GraphicsDriver_GraphicsDriver.cpp
// FUNCTION: 0x00868140
Graphics::GraphicsDriver::~GraphicsDriver() {}

// From src/Rendering/0x008689E0_D3DDriver_D3DGraphicsDriver_DrawBatchIndexedRange.cpp
// FUNCTION: 0x008689E0
void D3DDriver::D3DGraphicsDriver::DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10)
{
    D3DBatchIndex* batch = (D3DBatchIndex*)p1;
    batch->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

// From src/Rendering/0x0086A180_GraphicsStructures_Array_PushBack.cpp
// FUNCTION: 0x0086A180
void GraphicsStructures::Array::PushBack(Math::Vector4f* value)
{
    if (size == capacity) {
        double d;
        if (capacity != 0) {
            float f = (float)capacity;
            d = f * 1.4140000343322754;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Math::Vector4f* p = data + size;
    size = size + 1;
    if (p != value) {
        *p = *value;
    }
}
