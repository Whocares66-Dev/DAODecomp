#include <d3d9.h>
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

class D3DDriver {
public:
    static unsigned int GetVertexElementTypeSize(int type);
};

namespace GraphicsStructures {

class SpriteParticle;
template<class T> class ObjectNodeEmitterSprite {
public:
    bool GetVertexDeclaration(VertexElement* outElements);
private:
    char pad0[0x510];
    int unk510;
};

}

// FUNCTION: 0x00550160
bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexDeclaration(VertexElement* e)
{
    e[0].stream = 0;
    e[0].unk8 = D3DDECLTYPE_FLOAT3;
    e[0].usage = D3DDECLUSAGE_POSITION;
    e[0].usageIndex = 0;
    e[0].unk14 = 0;
    e[1].stream = 0;
    e[1].unk8 = D3DDECLTYPE_FLOAT4;
    e[1].usage = D3DDECLUSAGE_TEXCOORD;
    e[1].usageIndex = 0;
    e[1].unk14 = 0;
    e[2].stream = 0;
    e[2].unk8 = D3DDECLTYPE_D3DCOLOR;
    e[2].usage = D3DDECLUSAGE_COLOR;
    e[2].usageIndex = 0;
    e[2].unk14 = 0;
    unsigned count;
    if (unk510 == 0) {
        e[3].stream = -1;
        count = 4;
    }
    else {
        e[3].stream = 0;
        e[3].unk8 = D3DDECLTYPE_FLOAT3;
        e[3].usage = D3DDECLUSAGE_NORMAL;
        e[3].usageIndex = 0;
        e[3].unk14 = 0;
        e[4].stream = 0;
        e[4].unk8 = D3DDECLTYPE_FLOAT3;
        e[4].usage = D3DDECLUSAGE_BINORMAL;
        e[4].usageIndex = 0;
        e[4].unk14 = 0;
        e[5].stream = 0;
        e[5].unk8 = D3DDECLTYPE_FLOAT3;
        e[5].usage = D3DDECLUSAGE_TANGENT;
        e[5].usageIndex = 0;
        e[5].unk14 = 0;
        e[6].stream = -1;
        count = 7;
    }
    unsigned i = 0;
    unsigned bound = count - 1;
    if (bound > 0) {
        do {
            int off;
            if (i == 0)
                off = 0;
            else
                off = D3DDriver::GetVertexElementTypeSize(e[i - 1].unk8) + e[i - 1].unk4;
            e[i].unk4 = off;
            ++i;
        } while (i < bound);
    }
    return true;
}

