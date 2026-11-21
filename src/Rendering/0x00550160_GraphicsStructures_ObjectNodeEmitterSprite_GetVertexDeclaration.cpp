#include <d3d9.h>

class D3DDriver {
public:
    static unsigned int GetVertexElementTypeSize(int type);
};

namespace GraphicsStructures {

struct VertexElement {
    int stream;
    int offset;
    D3DDECLTYPE type;
    D3DDECLUSAGE usage;
    int unk10;
    int unk14;
};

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
    e[0].type = D3DDECLTYPE_FLOAT3;
    e[0].usage = D3DDECLUSAGE_POSITION;
    e[0].unk10 = 0;
    e[0].unk14 = 0;
    e[1].stream = 0;
    e[1].type = D3DDECLTYPE_FLOAT4;
    e[1].usage = D3DDECLUSAGE_TEXCOORD;
    e[1].unk10 = 0;
    e[1].unk14 = 0;
    e[2].stream = 0;
    e[2].type = D3DDECLTYPE_D3DCOLOR;
    e[2].usage = D3DDECLUSAGE_COLOR;
    e[2].unk10 = 0;
    e[2].unk14 = 0;
    unsigned count;
    if (unk510 == 0) {
        e[3].stream = -1;
        count = 4;
    }
    else {
        e[3].stream = 0;
        e[3].type = D3DDECLTYPE_FLOAT3;
        e[3].usage = D3DDECLUSAGE_NORMAL;
        e[3].unk10 = 0;
        e[3].unk14 = 0;
        e[4].stream = 0;
        e[4].type = D3DDECLTYPE_FLOAT3;
        e[4].usage = D3DDECLUSAGE_BINORMAL;
        e[4].unk10 = 0;
        e[4].unk14 = 0;
        e[5].stream = 0;
        e[5].type = D3DDECLTYPE_FLOAT3;
        e[5].usage = D3DDECLUSAGE_TANGENT;
        e[5].unk10 = 0;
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
                off = D3DDriver::GetVertexElementTypeSize(e[i - 1].type) + e[i - 1].offset;
            e[i].offset = off;
            ++i;
        } while (i < bound);
    }
    return true;
}

