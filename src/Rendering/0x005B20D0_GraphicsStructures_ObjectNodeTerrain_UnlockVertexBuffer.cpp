#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Stub.h"

namespace GraphicsStructures {
struct MeshData {
    int pad[0x2c / 4];
    void* buffer;
};

struct DataRef : public Stub {
    MeshData* ptr;
};

class ObjectNodeTerrain {
public:
    int pad[0x2c / 4];
    DataRef data;
    void UnlockVertexBuffer();
};
}

// FUNCTION: 0x005B20D0
void GraphicsStructures::ObjectNodeTerrain::UnlockVertexBuffer()
{
    if (data.ptr == 0)
        return;
    MeshData* m = (MeshData*)data.GetDword_0x0();
    void* v = m->buffer;
    Graphics::GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    dev->UnlockBuffer(v);
}
